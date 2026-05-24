#include <graphviz/gvc.h>
#include <graphviz/cgraph.h>

#include "LLRBTree.h"

// Создание узлов дерева и установка связей между родителями и потомками
Agnode_t *createNode(LLRBNode *node, Agraph_t *g) {
	Agnode_t *ptr = agnode(g, node->key, 1);
	if (node->color == RED) agsafeset(ptr, "color", "red", "");
	
	if (node->left) {
		Agnode_t *nextPtr = createNode(node->left, g);
		agedge(g, ptr, nextPtr, NULL, 1);
	}
	if (node->right) {
		Agnode_t *nextPtr = createNode(node->right, g);
		agedge(g, ptr, nextPtr, NULL, 1);
	}
	return ptr;
}

void LLRBTRender(LLRBTree *tree) {
	if (tree->head) {
		GVC_t* gvc = gvContext();
		Agraph_t* g = agopen("g", Agdirected, 0);
		
		createNode(tree->head, g);
		
		agsafeset(g, "dpi", "600", "");
		gvLayout(gvc, g, "dot");
		gvRenderFilename(gvc, g, "png", "tree.png");

		gvFreeLayout(gvc, g);
		agclose(g);
		gvFreeContext(gvc);
	}
}
