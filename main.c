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
		tree_print(root);
		printf("%d\n", tree_eval(root));
		node_delete(root);
	}

	return EXIT_SUCCESS;
}
