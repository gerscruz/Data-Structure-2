#include <stdio.h> //libreria basica para inputs and outputs
#include <stdlib.h> //libreria con funciones basicas. En este codigo de implemento cion el exit(EXIT_FAILURE);
#include <stdbool.h> //libreria para usar los tipos Boolean usado en la funcion hasEdge()

#define MAX_VERTICES 10
#define MAX_NODOS 10

typedef struct {
    int vertices;
    int edges;
    int currentEdge;
    int incideneMatrix[MAX_VERTICES][MAX_NODOS];
} Graph;

void initGraph(Graph *g, int newVertices, int newEdges){
    g -> vertices = newVertices;
    g -> edges = newEdges;
    g -> currentEdge = 0;

    for(int i = 0; i < newVertices; i++)
        for (int j = 0; j < newEdges; j++)
            g ->incideneMatrix[i][j] = 0;
}

Graph createGraph(int vertices, int edges){
    Graph g;

    if(vertices > MAX_VERTICES){
        puts("Cantidad de vertices mayor a la posible. \n");
        exit(EXIT_FAILURE);
    }
    if(edges > MAX_NODOS){
        puts("Cantidad de nodo mayor a la permitida. \n");
        exit(EXIT_FAILURE);
    }

    initGraph(&g, vertices, edges);

    return g;
}

void addEdge(Graph *g, int source, int edge){
    if (source == edge){
        puts("El origen y el destino no pueden ser iguales.\n");
        return;
    }

    if( g -> currentEdge > edge){
        puts("Ya no se permite agregar más aristas. \n");
        exit(EXIT_FAILURE);
    }

    //Add edge

        g->incideneMatrix[source][g -> currentEdge] = 1; //HEAD
        g->incideneMatrix[edge][g -> currentEdge] = -1; // TAIL
        g -> currentEdge += 1;

    /*if(source < g-> vertices && edge < g-> vertices){
        g->incideneMatrix[source][g -> currentEdge] = 1; //HEAD
        g->incideneMatrix[edge][g -> currentEdge] = -1; // TAIL
        g -> currentEdge += 1;
    }else{
        puts("El origen o el destino no corresponden a los nodos definidos en el grafo.\n");
        return;
    }*/


}

void printIncidenceMatrix(Graph *g){
    for(int i=0; i<g->vertices; i++){
        for(int j=0; j<g->vertices; j++){
            printf(" %d \t", g->incideneMatrix[i][j]);
        }
    puts("\n");
    }
}

int main(){

    Graph graph = createGraph(3, 3);

    addEdge(&graph, 0, 1);
    addEdge(&graph, 1, 2);

    printIncidenceMatrix(&graph);

    return 0;
}
