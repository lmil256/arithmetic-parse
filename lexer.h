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

extern const char *TOKEN_TYPE_STR[];

typedef struct _Lexer *LexerPtr;

LexerPtr create_lexer(const char *);
int lexer_eof(LexerPtr);
Token lexer_next();
Token lexer_peek();

#endif
