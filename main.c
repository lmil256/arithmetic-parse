#include <stdio.h>
#include <stdlib.h>
#include "parse.h"
#include "tree.h"

#define EXPR_SIZE 1024

int main()
{
	char expr[EXPR_SIZE];

	for (;;)
	{
		fgets(expr, EXPR_SIZE, stdin);
		NodePtr root = parse(expr);
		print_tree(root);
		printf("%d\n", eval_tree(root));
		delete_tree(root);
	}

	return 0;
}
