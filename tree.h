#ifndef TREE_H
#define TREE_H

#define STR_SIZE 1024

typedef enum
{
	NODE_NUMBER,
	NODE_OPERATOR
} NODE_TYPE;

typedef struct _Node *NodePtr;

struct _Node
{
	NODE_TYPE type;
	NodePtr lchild;
	NodePtr rchild;
	union
	{
		int ival;
		int cval;
	};
};

NodePtr node_create(NODE_TYPE);
void node_delete(NodePtr);
int tree_eval(NodePtr);
void tree_print(NodePtr);

#endif
