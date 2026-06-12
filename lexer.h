#ifndef LEXER_H
#define LEXER_H

typedef enum
{
	TOKEN_NONE,
	TOKEN_NUMBER,
	TOKEN_OPERATOR,
	TOKEN_PAREN,
} TOKEN_TYPE;

typedef struct
{
	TOKEN_TYPE type;
	union
	{
		int ival;
		char cval;
	};
} Token;

typedef struct _Lexer *LexerPtr;

LexerPtr lexer_create(const char *);
void lexer_delete(LexerPtr);
int lexer_eof(LexerPtr);
Token lexer_next(LexerPtr);
Token lexer_peek(LexerPtr);

#endif
