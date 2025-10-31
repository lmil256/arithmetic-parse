#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

const char *TOKEN_TYPE_STR[] =
{
	[TOKEN_NONE] = "TOKEN_NONE",
	[TOKEN_NUMBER] = "TOKEN_NUMBER",
	[TOKEN_OPERATOR] = "TOKEN_OPERATOR",
	[TOKEN_PAREN] = "TOKEN_PAREN",
};

struct _Lexer
{
	Token curr_token;
	const char *input;
	int input_pos;
};

static int input_eof(LexerPtr);
static char input_peek(LexerPtr);
static char input_next(LexerPtr);
static void read_next(LexerPtr);
static void read_number(LexerPtr);

LexerPtr create_lexer(const char *input)
{
	LexerPtr lexer = malloc(sizeof(struct _Lexer));

	lexer->input = input;
	lexer->input_pos = 0;
	read_next(lexer);

	return lexer;
}

int lexer_eof(LexerPtr lexer)
{
	return lexer->curr_token.type == TOKEN_NONE;
}

Token lexer_next(LexerPtr lexer)
{
	Token t = lexer->curr_token;

	if (t.type != TOKEN_NONE)
		read_next(lexer);

	return t;
}

Token lexer_peek(LexerPtr lexer)
{
	return lexer->curr_token;
}

static int input_eof(LexerPtr lexer)
{
	return input_peek(lexer) == '\0';
}

static char input_next(LexerPtr lexer)
{
	char c = lexer->input[lexer->input_pos];

	if (c != '\0')
		++lexer->input_pos;

	return c;
}

static char input_peek(LexerPtr lexer)
{
	return lexer->input[lexer->input_pos];
}

static void read_next(LexerPtr lexer)
{
	// Skip whitespace
	while (isspace((int) input_peek(lexer)))
		input_next(lexer);

	if (input_eof(lexer))
	{
		lexer->curr_token.type = TOKEN_NONE;
		return;
	}

	if (isdigit((int) input_peek(lexer)))
	{
		read_number(lexer);
		return;
	}

	switch (input_peek(lexer))
	{
		case '+':
		case '-':
		case '*':
		case '/':
		case '^':
			lexer->curr_token.type = TOKEN_OPERATOR;
			lexer->curr_token.cval = input_next(lexer);
			break;
		case '(':
		case ')':
			lexer->curr_token.type = TOKEN_PAREN;
			lexer->curr_token.cval = input_next(lexer);
			break;
		default:
			fprintf(stderr, "Unexpected character '%c' at position %d\n",
					input_peek(lexer), lexer->input_pos);

	}
}

static void read_number(LexerPtr lexer)
{
	int val = input_next(lexer) - '0';
	while (isdigit((int) input_peek(lexer)))
		val = val * 10 + input_next(lexer) - '0';

	lexer->curr_token.type = TOKEN_NUMBER;
	lexer->curr_token.ival = val;
}
