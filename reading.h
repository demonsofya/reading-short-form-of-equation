#include "lib/tree/diff_struct.h"

Tree_t *GetGraph();

Node_t *GetNumber(char **curr_symbol);
Node_t *GetSubstractionOrAddiction(char **curr_symbol);
Node_t *GetMultiplicationOrDivision(char **curr_symbol);
Node_t *GetBracket(char **curr_symbol);
Node_t *GetFunction(char **curr_symbol);
char *GetWord(char **curr_symbol, size_t data_len);
Node_t *GetPow(char **curr_symbol);
Node_t *GetVariable(char **curr_symbol);

void SyntaxError(const char *file_name, const char *function_name, int line_number);

void SkipSpaces(char **curr_pos);