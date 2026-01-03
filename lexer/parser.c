#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include "lexer.c"

Token currentToken;

void advance() {
    currentToken = getNextToken();
}

void syntaxError(const char* msg) {
    printf("Syntax error at LINE %d: %s\n", currentToken.line, msg);
    exit(1);
}

void match(TokenType expectedType, const char* expectedLexeme){
    if(currentToken.type != expectedType) {
        syntaxError("Unexpected token type\n");
    }
    
    else if(expectedLexeme != NULL && strcmp(expectedLexeme, currentToken.lexeme) != 0) {
        syntaxError("Unexpected token value\n");
    }

    advance();
}

int main() {

}