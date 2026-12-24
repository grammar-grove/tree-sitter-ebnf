#include "tree_sitter/parser.h"

enum TokenType { TERMINAL };

void *tree_sitter_ebnf_external_scanner_create(void) { return NULL; }
void tree_sitter_ebnf_external_scanner_destroy(void *payload) {}
unsigned tree_sitter_ebnf_external_scanner_serialize(void *payload, char *buffer) { return 0; }
void tree_sitter_ebnf_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

static bool is_blank(int32_t c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

// What can follow a terminal: an operator, a closing bracket, the end of the rule, a comment or the end of input.
static bool ends_terminal(const TSLexer *lexer) {
    switch (lexer->lookahead) {
    case ',':
    case '|':
    case ';':
    case '-':
    case ')':
    case ']':
    case '}':
    case '(':
        return true;
    default:
        return lexer->eof(lexer);
    }
}

// A quoted string. `\` escapes the next character, except that `\` plus the quote closes the string when what follows
// can follow a terminal: `"\"` is a lone backslash in ISO/IEC 14977, which has no escapes.
bool tree_sitter_ebnf_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
    if (!valid_symbols[TERMINAL]) {
        return false;
    }
    while (is_blank(lexer->lookahead)) {
        lexer->advance(lexer, true);
    }
    int32_t quote = lexer->lookahead;
    if (quote != '\'' && quote != '"') {
        return false;
    }
    lexer->advance(lexer, false);
    lexer->result_symbol = TERMINAL;
    bool has_escaped_quote = false;

    while (!lexer->eof(lexer)) {
        int32_t c = lexer->lookahead;
        lexer->advance(lexer, false);
        if (c == quote) {
            lexer->mark_end(lexer);
            return true;
        }
        if (c != '\\' || lexer->eof(lexer)) {
            continue;
        }
        bool escapes_quote = lexer->lookahead == quote;
        lexer->advance(lexer, false);
        if (escapes_quote) {
            lexer->mark_end(lexer);
            has_escaped_quote = true;
            while (is_blank(lexer->lookahead)) {
                lexer->advance(lexer, false);
            }
            if (ends_terminal(lexer)) {
                return true;
            }
        }
    }
    // Unterminated: end at the last `\"`, so that error recovery does not rescan from every quote inside. ~keep
    return has_escaped_quote;
}
