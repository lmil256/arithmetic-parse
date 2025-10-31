#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "tree.h"
#include "parse.h"

static Binding get_binding(char);
static NodePtr parse_expression(LexerPtr, int);
static void skip_char(LexerPtr, char);

NodePtr parse(const char *input)
{
	LexerPtr lexer = create_lexer(input);
	return parse_expression(lexer, 0);
}

static Binding get_binding(char operator)
{
	switch (operator)
	{
		case '+':
		case '-':
			return (Binding) { .lpower = 10, .rpower = 11 };
		case '*':
		case '/':
			return (Binding) { .lpower = 20, .rpower = 21 };
		case '^':
			return (Binding) { .lpower = 31, .rpower = 30 };
	}
	return (Binding) { .lpower = 0, .rpower = 0 };
}

static NodePtr parse_expression(LexerPtr lexer, int min_power)
{
	NodePtr left_node;

	switch (lexer_peek(lexer).type)
	{
		case TOKEN_NUMBER:
			left_node = create_node(NODE_NUMBER);
			left_node->ival = lexer_next(lexer).ival;
			break;
		case TOKEN_PAREN:
			skip_char(lexer, '(');
			left_node = parse_expression(lexer, 0);
			skip_char(lexer, ')');
			break;
		default:
			exit(1);
	}

	while (!lexer_eof(lexer))
	{
		if (lexer_peek(lexer).type == TOKEN_PAREN)
			break;

		NodePtr op_node = create_node(NODE_OPERATOR);
		op_node->cval = lexer_peek(lexer).cval;
		Binding binding = get_binding(op_node->cval);

		if (binding.lpower < min_power)
			break;

		lexer_next(lexer);

		NodePtr right_node = parse_expression(lexer, binding.rpower);

		// Organize nodes into tree
		op_node->lchild = left_node;
		op_node->rchild = right_node;
		left_node = op_node;
	}
	return left_node;
}

static void skip_char(LexerPtr lexer, char skip)
{
	char c = lexer_next(lexer).cval;

	if (c != skip)
	{
		fprintf(stderr, "Unexpected token '%c'\n", c);
		exit(1);
	}
}
