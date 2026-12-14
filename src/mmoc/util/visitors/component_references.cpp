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

#include "component_references.hpp"

namespace MicroModelica {
namespace Util {

std::set<std::string> ComponentReferences::collect(AST_Expression exp)
{
  if (exp == nullptr) {
    return std::set<std::string>();
  }
  return apply(exp);
}

void ComponentReferences::collect(AST_ExpressionList exps, std::set<std::string>& refs)
{
  if (exps == nullptr) {
    return;
  }
  AST_ExpressionListIterator it;
  foreach (it, exps) {
    std::set<std::string> exp_refs = collect(current_element(it));
    refs.insert(exp_refs.begin(), exp_refs.end());
  }
}

std::set<std::string> ComponentReferences::foldTraverseElement(AST_Expression exp)
{
  std::set<std::string> refs;
  switch (exp->expressionType()) {
  case EXPCOMPREF: {
    AST_Expression_ComponentReference cr = exp->getAsComponentReference();
    refs.insert(cr->name());
    AST_ExpressionListList indexes = cr->indexes();
    if (indexes != nullptr) {
      AST_ExpressionListListIterator it;
      foreach (it, indexes) {
        collect(current_element(it), refs);
      }
    }
    break;
  }
  case EXPCALL:
    collect(exp->getAsCall()->arguments(), refs);
    break;
  case EXPCALLARG:
    collect(exp->getAsCallArgs()->arguments(), refs);
    break;
  case EXPBRACE:
    collect(exp->getAsBrace()->arguments(), refs);
    break;
  case EXPOUTPUT:
    collect(exp->getAsOutput()->expressionList(), refs);
    break;
  case EXPIF: {
    AST_Expression_If ife = exp->getAsIf();
    std::set<std::string> cond = collect(ife->condition()), then = collect(ife->then()), else_exp = collect(ife->else_exp());
    refs.insert(cond.begin(), cond.end());
    refs.insert(then.begin(), then.end());
    refs.insert(else_exp.begin(), else_exp.end());
    collect(ife->elseif_list(), refs);
    break;
  }
  case EXPELSEIF: {
    std::set<std::string> cond = collect(exp->getAsElseIf()->condition()), then = collect(exp->getAsElseIf()->then());
    refs.insert(cond.begin(), cond.end());
    refs.insert(then.begin(), then.end());
    break;
  }
  default:
    break;
  }
  return refs;
}

std::set<std::string> ComponentReferences::foldTraverseElement(std::set<std::string> l, std::set<std::string> r, BinOpType bot)
{
  l.insert(r.begin(), r.end());
  return l;
}

std::set<std::string> ComponentReferences::foldTraverseElementUMinus(AST_Expression exp) { return collect(exp->getAsUMinus()->exp()); }

}  // namespace Util
}  // namespace MicroModelica
