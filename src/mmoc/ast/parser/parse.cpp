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

#include "parse.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <list>
#include <sstream>
#include <string>

#include <ast/class.hpp>
#include <ast/composition.hpp>
#include <ast/equation.hpp>
#include <ast/stored_definition.hpp>
#include <ast/parser/mocc_parser.h>

using namespace std;

AST_StoredDefinition parseFile(string filename, int *r)
{
  fstream in;
  int ret;
  MCC_Parser parser(false);
  if (filename.size()) {
    in.open(filename.c_str(), fstream::in);
    if (in.fail()) {
      cerr << "Could not open file " << filename.c_str() << endl;
      exit(-1);
    }
    ret = parser.parseFile(&in);
  } else {  // read from stdin
    ret = parser.parseFile(&cin);
  }
  if (ret == 0) {
    *r = 0;
    in.close();
    return parser.root();
  }
  *r = -1;
  in.close();
  return nullptr;
}

namespace {

/// Parse Modelica source held in memory. The parsers for expressions,
/// equations, statements and variable definitions wrap their input in a
/// model and parse it from a string stream; using a fixed temporary file
/// instead breaks concurrent mmoc processes.
AST_Class parseClassText(const string &text, int *r)
{
  istringstream in(text);
  MCC_Parser parser(false);
  if (parser.parseFile(&in) == 0) {
    *r = 0;
    return parser.root()->models()->front();
  }
  *r = -1;
  return nullptr;
}

}  // namespace

AST_Expression parseExpression(string exp, int *r)
{
  stringstream text;
  text << "model A equation x = " << exp << "; end A;";
  int ret;
  AST_Class c = parseClassText(text.str(), &ret);
  if (ret == 0) {
    *r = 0;
    return c->composition()->compositionList()->front()->getEquationsAlgs()->getEquations()->front()->getAsEquality()->right();
  }
  *r = -1;
  return nullptr;
}

AST_Equation parseEquation(string exp, int *r)
{
  stringstream text;
  text << "model A equation " << exp << "; end A;";
  int ret;
  AST_Class c = parseClassText(text.str(), &ret);
  if (ret == 0) {
    *r = 0;
    return c->composition()->compositionList()->front()->getEquationsAlgs()->getEquations()->front();
  }
  *r = -1;
  return nullptr;
}

AST_Statement parseStatement(string exp, int *r)
{
  stringstream text;
  text << "model A initial algorithm " << exp << "; end A;";
  int ret;
  AST_Class c = parseClassText(text.str(), &ret);
  if (ret == 0) {
    *r = 0;
    return c->composition()->compositionList()->front()->getEquationsAlgs()->getAlgorithms()->front();
  }
  *r = -1;
  return nullptr;
}

AST_ElementList parseVariables(string variable_definition, int *r)
{
  stringstream text;
  text << "model A " << variable_definition << " end A;";
  int ret;
  AST_Class c = parseClassText(text.str(), &ret);
  if (ret == 0) {
    *r = 0;
    return c->composition()->elementList();
  }
  *r = -1;
  return nullptr;
}

AST_Class parseClass(string filename, int *r)
{
  AST_StoredDefinition sd = parseFile(filename, r);
  if (r[0] == 0) {
    return sd->models()->front();
  }
  return nullptr;
}
