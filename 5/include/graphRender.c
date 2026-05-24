#include <graphviz/gvc.h>
#include <graphviz/cgraph.h>

#include "utilities/utilities.h"
#include "graph.h"

void createNG(Graph *graph, Agraph_t *g) {
	GNode *fromNode, *toNode;
	UList *list;
	Agnode_t *from, *to;
	Agedge_t *e;
	char desc[16];
	for (int i = 0; i < graph->size; i++) {
		fromNode = &(graph->nodes[i]);
		from = agnode(g, fromNode->name, 1);
		list = checkL(fromNode->list);
		while (list) {
			toNode = list->info.toNode;
			if (fromNode <= toNode) {
				to = agnode(g, toNode->name, 1);
				sprintf(desc, "%d", list->info.score);
				e = agedge(g, from, to, desc, 1);
				agsafeset(e, "label", desc, "");
			}
			list = checkL(NULL);
		}
	}
}

void renderG(Graph *graph) {
	GVC_t* gvc = gvContext();
	Agraph_t* g = agopen("g", Agundirected, 0);
	
	createNG(graph, g);
	
	agsafeset(g, "dpi", "600", "");
	gvLayout(gvc, g, "dot");
	gvRenderFilename(gvc, g, "png", "graph.png");

	gvFreeLayout(gvc, g);
	agclose(g);
	gvFreeContext(gvc);
}