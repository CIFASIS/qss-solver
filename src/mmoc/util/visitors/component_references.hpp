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


#pragma once

#include <set>
#include <string>

#include <util/ast_util.hpp>

namespace MicroModelica {
namespace Util {

/// Collect the names of all the component references used in an expression,
/// including the ones used in array indexes, function call arguments and
/// conditional expressions.
class ComponentReferences : public AST_Expression_Visitor<std::set<std::string>> {
  public:
  ComponentReferences(){};
  ~ComponentReferences() = default;

  /// Same as apply, but a null expression has no references.
  std::set<std::string> collect(AST_Expression exp);

  private:
  std::set<std::string> foldTraverseElement(AST_Expression exp);
  std::set<std::string> foldTraverseElement(std::set<std::string> l, std::set<std::string> r, BinOpType bot);
  std::set<std::string> foldTraverseElementUMinus(AST_Expression exp);
  void collect(AST_ExpressionList exps, std::set<std::string>& refs);
};

}  // namespace Util
}  // namespace MicroModelica
