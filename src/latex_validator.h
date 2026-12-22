#ifndef LATEX_VALIDATOR_H_INCLUDED
#define LATEX_VALIDATOR_H_INCLUDED

#include <string>

using namespace std;

namespace tex {

/**
 * Syntax pre-check of a LaTeX formula before parsing.
 * Throws tex::ex_parse (declared in common.h) with a position hint when an error is found.
 */
void validateLatexFormula(const wstring& latex);

}  // namespace tex

#endif  // LATEX_VALIDATOR_H_INCLUDED
