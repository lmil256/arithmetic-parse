#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

static void print_node(NodePtr, const char *, int);

NodePtr create_node(NODE_TYPE type)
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

void delete_tree(NodePtr root)
{
	if (root->lchild != NULL)
		delete_tree(root->lchild);
	if (root->rchild != NULL)
		delete_tree(root->rchild);
	free(root);
}

int eval_tree(NodePtr root)
{
	int lval;
	int rval;

	if (root->type == NODE_NUMBER)
		return root->ival;

	lval = eval_tree(root->lchild);
	rval = eval_tree(root->rchild);
	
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
			exit(1);
	}
}

void print_tree(NodePtr root)
{
	if (root->type == NODE_OPERATOR)
	{
		printf("%c\n", root->cval);
		print_node(root->rchild, "", 1);
		print_node(root->lchild, "", 0);
	}
	else
		printf("%d\n", root->ival);
}

static void print_node(NodePtr node, const char *indent, int first)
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
		print_node(node->rchild, new_indent, 1);
	if (node->lchild != NULL)
		print_node(node->lchild, new_indent, 0);
}
