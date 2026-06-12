#ifndef PARSE_H
#define PARSE_H
#include "lexer.h"
#include "tree.h"

typedef struct
{
	int lpower;
	int rpower;
} Binding;

NodePtr parse(const char *);

#endif
