#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER, 
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_DELIMITER,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char lexeme[64];
    int line;
} Token;

FILE* fp;
int line = 1;

char keywords[2][10] = {"int", "float"};
char operators[4] = {'+', '-', '*', '/'};
char delimiters[2] = {',', ';'};

bool isKeyword(char word[]) {
    for(int i = 0; i < 2; i++) {
        if(strcmp(word, keywords[i]) == 0) return true;
    }
    return false;
}

bool isOperator(char ch) {
    for(int i = 0; i < 4; i++) {
        if(ch == operators[i]) return true;
    }
    return false;
}

bool isDelimiter(char ch) {
    for(int i = 0; i < 2; i++){
        if(ch == delimiters[i]) return true;
    }

    return false;
}

Token getNextToken() {
    Token token;
    char ch;

    while((ch = fgetc(fp)) != EOF) {
        if(isspace(ch)) {
            if(ch == '\n') line++;
            continue;
        }
        
        if(isalpha(ch) || ch == '_') {
            char word[20];
            int idx = 0;

            while(isalnum(ch) || ch == '_') {
                word[idx++] = ch;
                ch = fgetc(fp);
            }
            ungetc(ch, fp);
            word[idx] = '\0';

            strcpy(token.lexeme, word);
            token.line = line;
            token.type = isKeyword(word) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
        
            return token;
        }
        else if(isdigit(ch)) {
            char num[20];
            int idx = 0;

            while(isdigit(ch)){
                num[idx++] = ch;
                ch = fgetc(fp);
            }

            ungetc(ch, fp);
            num[idx] = '\0';

            token.type = TOKEN_NUMBER;
            strcpy(token.lexeme, num);
            token.line = line;

            return token;
        }
        else if(isOperator(ch)) {
            token.type = TOKEN_OPERATOR;

            char s[2];
            s[0] = ch;
            s[1] = '\0';

            strcpy(token.lexeme, s);
            token.line = line;

            return token;
        }
        else if(isDelimiter(ch)) {
            token.type = TOKEN_DELIMITER;

            char s[2];
            s[0] = ch;
            s[1] = '\0';

            strcpy(token.lexeme, s);
            token.line = line;

            return token;
        }
        else {
            printf("Skip for now\n");
        }
    }

    token.type = TOKEN_EOF;
    strcpy(token.lexeme, "EOF");
    token.line = line;

    return token;
}

const char* tokenTypeToString(TokenType type) {
    switch(type) {
        case TOKEN_KEYWORD: return "KEYWORD";
        case TOKEN_IDENTIFIER: return "IDENTIFIER";
        case TOKEN_NUMBER: return "NUMBER";
        case TOKEN_OPERATOR: return "OPERATOR";
        case TOKEN_DELIMITER: return "DELIMITER";
        case TOKEN_EOF: return "EOF";
        default: return "UNKNOWN";
    }
}

int main() {
    fp = fopen("E:/Compiler Design/input/test.c", "r");

    if(!fp) {
        printf("Unable to open file.\n");
        return 1;
    } else {
        printf("File opened successfully\n");
    }

    Token t;
    do {
        t = getNextToken();
        printf("[LINE: %d] %s: %s\n", t.line, tokenTypeToString(t.type), t.lexeme);
    } while(t.type != TOKEN_EOF);

    fclose(fp);
    return 0;
}