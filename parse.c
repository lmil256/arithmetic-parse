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
	LexerPtr lexer = lexer_create(input);
	NodePtr root = parse_expression(lexer, 0);
	lexer_delete(lexer);
	return root;
}

static Binding get_binding(char operator)
{
	switch (operator)
	{
		case '+':
		case '-':
			return (Binding) {.lpower = 10, .rpower = 11};
		case '*':
		case '/':
			return (Binding) {.lpower = 20, .rpower = 21};
		case '^':
			return (Binding) {.lpower = 31, .rpower = 30};
	}
	return (Binding) {.lpower = 0, .rpower = 0};
}

static NodePtr parse_expression(LexerPtr lexer, int min_power)
{
	NodePtr left_node, op_node, right_node;

	switch (lexer_peek(lexer).type)
	{
		case TOKEN_NUMBER:
			left_node = node_create(NODE_NUMBER);
			left_node->ival = lexer_next(lexer).ival;
			break;
		case TOKEN_PAREN:
			skip_char(lexer, '(');
			left_node = parse_expression(lexer, 0);
			skip_char(lexer, ')');
			break;
		case TOKEN_OPERATOR:
			fprintf(stderr, "Unexpected token '%c'", lexer_peek(lexer).cval);
			exit(EXIT_FAILURE);
		case TOKEN_NONE:
			fprintf(stderr, "Unexpected EOF\n");
			exit(EXIT_FAILURE);
	}

	while (!lexer_eof(lexer))
	{
		// If we're at the end of a parenthesized expression
		if (lexer_peek(lexer).type == TOKEN_PAREN)
			break;

		// Parse the operator
		if (lexer_peek(lexer).type != TOKEN_OPERATOR)
		{
			fprintf(stderr, "Expected operator\n");
			exit(EXIT_FAILURE);
		}
		op_node = node_create(NODE_OPERATOR);
		op_node->cval = lexer_peek(lexer).cval;
		Binding binding = get_binding(op_node->cval);

		if (binding.lpower < min_power)
			break;

		lexer_next(lexer);

		right_node = parse_expression(lexer, binding.rpower);

		// Organize nodes into tree
		op_node->lchild = left_node;
		op_node->rchild = right_node;
		left_node = op_node;
	}
	return left_node;
}

static void skip_char(LexerPtr lexer, char skip)
{
	if (lexer_eof(lexer))
	{
		fprintf(stderr, "Unexpected EOF\n");
		exit(EXIT_FAILURE);
	}

	Token t = lexer_next(lexer);

	if (t.type == TOKEN_NUMBER)
	{
		fprintf(stderr, "Unexpected token %d", t.ival);
		exit(EXIT_FAILURE);
	}

	if (t.cval != skip)
	{
		fprintf(stderr, "Unexpected token '%c'\n", t.cval);
		exit(EXIT_FAILURE);
	}
}
