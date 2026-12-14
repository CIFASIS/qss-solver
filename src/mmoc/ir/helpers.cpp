/*****************************************************************************

 This file is part of QSS Solver.

 QSS Solver is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 QSS Solver is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with QSS Solver.  If not, see <http://www.gnu.org/licenses/>.

 ******************************************************************************/

#include <sstream>

#include "helpers.hpp"

#include <generator/macros.hpp>
#include <ir/built_in_functions.hpp>
#include <ir/equation.hpp>
#include <ir/expression.hpp>
#include <util/error.hpp>
#include <util/model_config.hpp>
#include <util/util.hpp>
#include <util/visitors/get_index_variables.hpp>
#include <util/visitors/is_constant_expression.hpp>

namespace MicroModelica {
using namespace Deps;
using namespace Util;
using namespace Generator;
namespace IR {

/* ExternalFunction Class Implementation */

ExternalFunction::ExternalFunction(string lvalue, string name, AST_ExpressionList args) : _lvalue(lvalue), _name(name), _args(args) {}

std::ostream& operator<<(std::ostream& out, const ExternalFunction& e)
{
  list<string> ret;
  stringstream buffer;
  if (!e._lvalue.empty()) {
    buffer << e._lvalue << " = ";
  }
  buffer << e._name << "(";
  if (e._args != nullptr) {
    AST_ExpressionListIterator it;
    unsigned int count = 0;
    foreach (it, e._args) {
      AST_Expression arg = current_element(it);
      Expression ex(arg);
      // Scalar output variables used as arguments of the external call must
      // be passed by reference, so the external function can write them.
      // With several outputs they are already pointer parameters of the
      // generated wrapper; with a single output they are local doubles.
      bool scalar_output_arg = false;
      if (ex.isReference() && !arg->getAsComponentReference()->hasIndexes()) {
        Option<Util::Variable> var = ex.reference();
        if (var && var->isOutput() && !var->isArray()) {
          scalar_output_arg = true;
          buffer << (ModelConfig::instance().functionOutputs() ? "" : "&") << var->name();
        }
      }
      if (!scalar_output_arg) {
        buffer << ex;
      }
      if (++count < e._args->size()) {
        buffer << ",";
      }
    }
  }
  buffer << ");";
  out << buffer.str();
  return out;
}

/* CompiledFunction Class Implementation */

CompiledFunction::CompiledFunction() : _name(), _prototype(), _includeDirectory(), _libraryDirectory(), _libraries() {}

CompiledFunction::CompiledFunction(string name, string includeDir, string libraryDir, SymbolTable& libraries, string prefix)
    : _name(name), _prefix(prefix), _prototype(), _includeDirectory(includeDir), _libraryDirectory(libraryDir), _libraries(libraries)
{
}

std::ostream& operator<<(std::ostream& out, const CompiledFunction& cf)
{
  out << cf.print();
  return out;
}

string CompiledFunction::print() const
{
  ModelConfig::instance().setCompiledFunctionVar(true);
  stringstream buffer;
  buffer << _prefix + _name << "(";
  AST_ExpressionListIterator it;
  int size = _arguments->size(), i = 0;
  foreach (it, _arguments) {
    i++;
    Expression ex(current_element(it));
    buffer << ex;
    buffer << (i < size ? ", " : "");
  }
  if (size > 0 && _output_arguments->size()) {
    buffer << ", ";
  }
  size = _output_arguments->size();
  i = 0;
  foreach (it, _output_arguments) {
    i++;
    Expression ex(current_element(it));
    if (ex.isReference()) {
      Option<Variable> var = ex.reference();
      assert(var);
      if (ModelConfig::instance().functionCode()) {
        if (var->isArray()) {
          buffer << "&";
        }
      } else {
        buffer << "&";
      }
    }
    buffer << ex;
    buffer << (i < size ? ", " : "");
  }
  buffer << ")";
  ModelConfig::instance().setCompiledFunctionVar(false);
  return buffer.str();
}

/* CompiledPackage Class Implementation */

CompiledPackage::CompiledPackage() {}

CompiledPackage::CompiledPackage(string name) : _name(name), _cft(), _objects() {}

CompiledPackage::CompiledPackage(string name, CompiledFunctionTable cft, ImportTable objects) : _name(name), _cft(cft), _objects(objects) {}

string CompiledPackage::name() { return _name; }

string CompiledPackage::prefix() { return "__" + _name + "__"; }

CompiledFunctionTable CompiledPackage::definitions() { return _cft; }

ImportTable CompiledPackage::objects() { return _objects; }

SymbolTable CompiledPackage::linkLibraries()
{
  SymbolTable ret;
  CompiledFunctionTable::iterator it;
  for (CompiledFunction cf = _cft.begin(it); !_cft.end(it); cf = _cft.next(it)) {
    if (cf.hasLibraries()) {
      ret.merge(cf.libraries());
    }
  }
  return ret;
}

SymbolTable CompiledPackage::libraryDirectories()
{
  SymbolTable ret;
  CompiledFunctionTable::iterator it;
  for (CompiledFunction cf = _cft.begin(it); !_cft.end(it); cf = _cft.next(it)) {
    if (cf.hasLibraryDirectory()) {
      string ld = cf.libraryDirectory();
      ret.insert(ld, ld);
    }
  }
  return ret;
}

SymbolTable CompiledPackage::includeDirectories()
{
  SymbolTable ret;
  CompiledFunctionTable::iterator it;
  for (CompiledFunction cf = _cft.begin(it); !_cft.end(it); cf = _cft.next(it)) {
    if (cf.hasIncludeDirectory()) {
      string id = cf.includeDirectory();
      ret.insert(id, id);
    }
  }
  return ret;
}

/* Function Printer implementation */

string FunctionPrinter::loop(int end)
{
  stringstream buffer;
  buffer << "for (idx = 0; idx <" << end << "; idx++) {";
  return buffer.str();
}

string FunctionPrinter::endLoop()
{
  stringstream buffer;
  buffer << "}";
  return buffer.str();
}

string FunctionPrinter::beginSwitch()
{
  stringstream buffer;
  buffer << "switch(idx) {";
  return buffer.str();
}

string FunctionPrinter::endSwitch() { return "}"; }

string FunctionPrinter::beginExpression(string token, Option<Range> range) const
{
  stringstream buffer;
  if (range) {
    buffer << "if (_is_var" << token << "(idx)) {" << endl;
    buffer << TAB << "_get" << token << "_idxs(idx);" << endl;
    range->addLocalVariables();
  } else {
    buffer << TAB << "case " << token << ": {" << endl;
  }
  return buffer.str();
}

string FunctionPrinter::endExpression(Option<Range> range, FUNCTION_PRINTER::ReturnStatementType ret) const
{
  stringstream buffer;
  // For ranged expressions the return statement is printed inside the dimension guards
  // (see returnStatement), several equations can define the same variable, so the
  // remaining blocks must be reachable when the guards of this one don't hold.
  if (!range) {
    switch (ret) {
    case FUNCTION_PRINTER::Return:
      buffer << "return;" << endl;
      break;
    case FUNCTION_PRINTER::Break:
      buffer << "break;" << endl;
      break;
    case FUNCTION_PRINTER::Continue:
      buffer << "continue;" << endl;
      break;
    }
    buffer << TAB;
  }
  buffer << "}";
  return buffer.str();
}

string FunctionPrinter::returnStatement(Option<Range> range, FUNCTION_PRINTER::ReturnStatementType ret) const
{
  if (!range) {
    return "";
  }
  switch (ret) {
  case FUNCTION_PRINTER::Return:
    return "return;";
  case FUNCTION_PRINTER::Continue:
    return "continue;";
  default:
    return "";
  }
}

vector<string> FunctionPrinter::constantIndexGuards(Index index) const
{
  // Dimensions of the variable fixed by a constant index, e.g. u[1,j] only holds for _d1 == 1.
  vector<string> guards;
  if (index.isEmpty()) {
    return guards;
  }
  int dims = index.dimension();
  for (int dim = 0; dim < dims; dim++) {
    if (!index.hasVariable(dim)) {
      stringstream guard;
      guard << "_d" << dim + 1 << " == " << index.constant(dim);
      guards.push_back(guard.str());
    }
  }
  return guards;
}

string FunctionPrinter::endDimGuards(Option<Range> range) const
{
  if (range) {
    stringstream buffer;
    buffer << "}" << endl;
    return buffer.str();
  }
  return "";
}

string FunctionPrinter::beginDimGuards(string token, string args, Option<Range> range, std::multimap<std::string, int> used_variables,
                                       vector<string> index_guards) const
{
  stringstream buffer;
  if (range) {
    buffer << TAB << "_apply_usage" << token << "(" << args << ");" << endl;
    vector<string> conditions = index_guards;
    RangeDefinitionTable ranges = range->definition();
    RangeDefinitionTable::iterator it;
    for (RangeDefinition rd = ranges.begin(it); !ranges.end(it); rd = ranges.next(it)) {
      string variable = ranges.key(it);
      if (used_variables.find(variable) != used_variables.end()) {
        stringstream condition;
        condition << "(" << variable << " >= " << rd.begin() << " && " << variable << " <= " << rd.end() << ")";
        conditions.push_back(condition.str());
      }
    }
    buffer << TAB << "if (";
    if (conditions.empty()) {
      buffer << "1";
    }
    for (size_t i = 0; i < conditions.size(); i++) {
      buffer << (i > 0 ? " && " : "") << conditions[i];
    }
    buffer << ") {" << endl;
    range->addLocalVariables();
  }
  return buffer.str();
}

string FunctionPrinter::algebraic(Equation alg, bool reduction)
{
  stringstream buffer;
  Option<Range> range = alg.range();
  bool reduction_range = reduction && range;
  if (reduction_range) {
    buffer << range.get();
  }
  buffer << TAB << alg;
  if (reduction_range) {
    buffer << range.get().end() << endl;
  }
  return buffer.str();
}

string FunctionPrinter::getIndexes(string var, Option<Range> range, int offset, bool modelica_index) const
{
  stringstream buffer;
  if (range) {
    map<string, string> parsed_indexes = parseIndexes(var, range, offset, modelica_index);
    for (auto index_def : parsed_indexes) {
      buffer << TAB << index_def.first << " = " << index_def.second << endl;
    }
  }
  return buffer.str();
}

map<int, string> FunctionPrinter::parseConstants(Expression ref) const
{
  map<int, string> ctes;
  list<Expression> indexes = ref.indexes();
  int i = 1;
  for (Expression exp : indexes) {
    IsConstantExpression constant_exp;
    if (constant_exp.apply(exp.expression())) {
      ctes[i] = exp.print();
    }
    i++;
  }
  return ctes;
}

map<string, string> FunctionPrinter::parseIndexes(string var, Option<Range> range, int offset, bool modelica_index) const
{
  map<string, string> parsed_indexes;
  if (range) {
    RangeDefinitionTable rdt = range->definition();
    RangeDefinitionTable::iterator it;
    int size = rdt.size(), i = 0, idx = 0;
    stringstream offset_var;
    offset_var << "(" << var;
    if (offset > 0) {
      offset_var << "-" << offset;
    }
    offset_var << ")";
    string alligned_var = offset_var.str();
    for (RangeDefinition rd = rdt.begin(it); !rdt.end(it); rd = rdt.next(it), idx++) {
      stringstream key;
      stringstream def;
      key << rdt.key(it);
      def << (i + 1 < size ? div(mod(alligned_var, idx - 1, range), idx, range) : mod(alligned_var, idx - 1, range))
          << (modelica_index ? "+ 1;" : ";") << (i + 1 < size ? "\\" : "");
      parsed_indexes[key.str()] = def.str();
      i++;
    }
  }
  return parsed_indexes;
}

string FunctionPrinter::printAlgebraicGuards(Equation alg, Index usage)
{
  stringstream buffer;
  string arguments;
  FunctionPrinter printer;
  Option<Range> range = alg.range();
  if (range) {
    Index revert = usage.replace();
    arguments = revert.usageExp();
  }
  buffer << printer.beginDimGuards(alg.applyId(), arguments, range, alg.usedVariables());
  return buffer.str();
}

string FunctionPrinter::accessMacros(string token, int offset, Option<Range> range, bool modelica_index) const
{
  stringstream macros;
  if (range && !range->isEmpty()) {
    macros << "#define _is_var" << token << "(idx) ";
    macros << "idx >= " << offset << " && ";
    macros << "idx < " << offset + range->size() << endl;
    macros << "#define _get" << token << "_idxs(idx)\\" << endl;
    macros << TAB << getIndexes("idx", range, offset, modelica_index);
  }
  return macros.str();
}

string FunctionPrinter::mod(string idx, int dim, Option<Range> range) const
{
  if (dim < 0) {
    return idx;
  }
  stringstream buffer;
  buffer << "(" << mod(idx, dim - 1, range) << "%" << range->rowSize(dim) << ")";
  return buffer.str();
}

string FunctionPrinter::div(string idx, int dim, Option<Range> range) const
{
  stringstream buffer;
  buffer << "(" << idx << "/" << range->rowSize(dim) << ")";
  return buffer.str();
}

string FunctionPrinter::outputVariableName(Expression exp, Option<Range> range)
{
  assert(exp.isReference());
  stringstream buffer;
  Option<Variable> var = exp.reference();
  assert(var);
  buffer << "\"" << var->name();
  if (var->isArray()) {
    buffer << "[";
  }
  if (range) {
    buffer << range->getPrintDimensionVarsString() << "]\"," << exp.usage();
  } else if (var->isArray()) {
    buffer << exp.usage() << "]\"";
  } else {
    buffer << exp.usage() << "\"";
  }
  return buffer.str();
}

string FunctionPrinter::equationVariableMacros(Option<Range> range, Expression lhs, string id) const
{
  stringstream buffer;
  if (range) {
    GetIndexVariables index_usage;
    RangeDefinitionTable range_def = range->definition();
    buffer << "#define _get" << id << "_var_idxs";
    buffer << "(row, var)\\" << endl;
    multimap<string, int> usage = index_usage.apply(lhs.expression());
    map<string, string> parse_row = parseIndexes("row", range, 1);
    map<int, string> ctes = parseConstants(lhs);
    int i = 1, size = usage.size();
    static const bool USE_RANGE_DIM_VARS = true;
    for (auto index : usage) {
      string local_range_var = range->getDimensionVar(index.second, USE_RANGE_DIM_VARS);
      buffer << TAB << local_range_var << " = ";
      buffer << range_def[index.first]->cBegin() << " + " << parse_row[index.first];
      buffer << ((i + 1 <= size) ? "\n" : "\\\n");
      i++;
    }
    size = ctes.size();
    for (auto index : ctes) {
      string local_range_var = range->getDimensionVar(index.first, USE_RANGE_DIM_VARS);
      buffer << TAB << local_range_var << " = " << index.second << ";\\\n";
    }
    vector<string> exps;
    exps.push_back(lhs.dimVariables(USE_RANGE_DIM_VARS));
    Expression a_exp = Expression::generate(lhs.reference()->name(), exps);
    Index var_ind(a_exp);
    buffer << TAB << "var = " << var_ind << ";";
  }
  return buffer.str();
}

string FunctionPrinter::jacMacrosAccess(Equation eq, string index, string tab) const
{
  stringstream code;
  if (eq.hasRange()) {
    Option<Variable> var = eq.LHSVariable();
    assert(var);
    code << tab << "_get" << eq.applyId() << "_var_idxs(" << index << ", eq_var);" << endl;
    code << tab << "_get" << var.get() << "_idxs(eq_var);" << endl;
    eq.range()->addRangeLocalVariables();
    eq.range()->addLocalVariables();
  }
  return code.str();
}

Input::Input(Index idx, Option<Range> range, int id) : _idx(idx), _range(range), _id(id) {}

string Input::print() const
{
  stringstream buffer;
  Macros m;
  string block = "";
  if (_range) {
    buffer << _range.get();
    block += TAB;
  }
  buffer << block << "modelData->IT[" << m.usage(token(), _range, _id) << "] = " << _idx << ";" << endl;
  if (_range) {
    buffer << _range->end();
  }
  return buffer.str();
}

string Input::token() const
{
  stringstream buffer;
  buffer << "_input_" << _id;
  return buffer.str();
}

string Input::macro() const
{
  Macros m;
  return m.indexMacro(token(), _range, _id);
}

ostream& operator<<(std::ostream& out, const Input& i)
{
  out << i.print();
  return out;
}

}  // namespace IR
}  // namespace MicroModelica
