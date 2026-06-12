#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

static void node_print(NodePtr, const char *, int);

NodePtr node_create(NODE_TYPE type)
{
	NodePtr node = malloc(sizeof(struct _Node));
	node->type = type;
	node->lchild = node->rchild = NULL;
	if (node->type == NODE_NUMBER)
		node->ival = 0;
	else
		node->cval = '\0';

	return node;
}

void node_delete(NodePtr root)
{
	if (root->lchild != NULL)
		node_delete(root->lchild);
	if (root->rchild != NULL)
		node_delete(root->rchild);
	free(root);
}

int tree_eval(NodePtr root)
{
	int lval;
	int rval;

	if (root->type == NODE_NUMBER)
		return root->ival;

	lval = tree_eval(root->lchild);
	rval = tree_eval(root->rchild);
	
	switch (root->cval)
	{
		case '+':
			return lval + rval;
		case '-':
			return lval - rval;
		case '*':
			return lval * rval;
		case '/':
			return lval / rval;
		case '^':
			return (int) round(pow(lval, rval));
		default:
			fprintf(stderr, "Invalid operator on tree: '%c'\n", root->cval);
			exit(EXIT_FAILURE);
	}
}

void tree_print(NodePtr root)
{
	if (root->type == NODE_OPERATOR)
	{
		printf("%c\n", root->cval);
		node_print(root->rchild, "", 1);
		node_print(root->lchild, "", 0);
	}
	else
		printf("%d\n", root->ival);
}

static void node_print(NodePtr node, const char *indent, int first)
{
	char new_indent[STR_SIZE];
	strncpy(new_indent, indent, STR_SIZE);
	printf(indent);
	if (first)
	{
		printf("├─R:");
		strncat(new_indent, "│   ", STR_SIZE - strlen(indent));
	}
	else
	{
		printf("└─L:");
		strncat(new_indent, "    ", STR_SIZE - strlen(indent));
	}

	if (node->type == NODE_NUMBER)
		printf("%d\n", node->ival);
	else
		printf("%c\n", node->cval);

	if (node->rchild != NULL)
		node_print(node->rchild, new_indent, 1);
	if (node->lchild != NULL)
		node_print(node->lchild, new_indent, 0);
}
