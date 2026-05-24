#include <graphviz/gvc.h>
#include <graphviz/cgraph.h>

#include "binTree.h"

// Создание узлов дерева и установка связей между родителями и потомками
Agnode_t *createNode(bTNode *node, Agraph_t *g) {
	char id[16];
	sprintf(id, "%u:%u", node->key, node->release);
	
	Agnode_t *ptr = agnode(g, id, 1);
	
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

// Установка связей в прошитом дереве
// mode = 0 - прошивка прямая
// mode = 1 - прошивка обратная
Agnode_t *linkNode(bTNode *node, Agraph_t *g, int mode) {
	char id[16];
	sprintf(id, "%u:%u", node->key, node->release);
	Agnode_t *ptr = agnode(g, id, 1);
	
	if (mode) {
		if (node->prev) {
			Agnode_t *prevPtr = linkNode(node->prev, g, mode);
			Agedge_t *edge = agedge(g, ptr, prevPtr, NULL, 1);
			agsafeset(edge, "color", "red", "");
		}
	} else {
		if (node->next) {
			Agnode_t *nextPtr = linkNode(node->next, g, mode);
			Agedge_t *edge = agedge(g, ptr, nextPtr, NULL, 1);
			agsafeset(edge, "color", "red", "");
		}
	}
	return ptr;
}

void renderBT(bTree *tree, int mode) {
	GVC_t* gvc = gvContext();
	Agraph_t* g = agopen("g", Agdirected, 0);
	
	createNode(tree->head, g);
	if (mode == 2 || mode == 1) linkNode(minBTN(tree->head), g, 0);
	if (mode == 2) linkNode(maxBTN(tree->head), g, 1);
		
	agsafeset(g, "dpi", "600", "");
	gvLayout(gvc, g, "dot");
	gvRenderFilename(gvc, g, "png", "tree.png");

	gvFreeLayout(gvc, g);
	agclose(g);
	gvFreeContext(gvc);
}
