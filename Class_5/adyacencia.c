#include <stdio.h> //libreria basica para inputs and outputs
#include <stdlib.h> //libreria con funciones basicas. En este codigo de implemento cion el exit(EXIT_FAILURE);
#include <stdbool.h> //libreria para usar los tipos Boolean usado en la funcion hasEdge()

#define MAX_VERTICES 10

typedef struct {
    int vertices;
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

//Operations

void initGraph(Graph *g, int newVertices){//el * es para, utilizando la direccion que da &, va a la dirrecion
    g -> vertices = newVertices;
    for(int i = 0; i < newVertices; i++){
        for(int j = 0; j < newVertices; j++){
            g->adjacencyMatrix[i][j] = 0;
        }
    }
}

Graph createGraph(int vertices){ 
    Graph g;

    if(vertices > MAX_VERTICES){
        puts("Cantidad de vertices superior a la permitida.\n");
        exit(EXIT_FAILURE);
    }
                            //& trae la dirreccion donde vive
    initGraph(&g, vertices);// le manda la direccion y en la funcion va a la direccion

    return g; 
}

void addEdge(Graph *g, int source, int destination){
    if (source == destination){
        puts("El origen y el destino no pueden ser iguales.\n");
        return;
    }

    if(source < g->vertices && destination < g->vertices){
        g->adjacencyMatrix[source][destination] = 1;
        g->adjacencyMatrix[destination][source] = 1; // removed in directed graph
    }else{
        puts("El origen o el destino no corresponden a los nodos definidos en el grafo.\n");
        return;
    }

}

bool hasEdge(Graph *g, int source, int destination){
    bool has = false;
    if(source < g->vertices && destination < g->vertices){
        if(g->adjacencyMatrix[source][destination] == 1){
            has = true;
        }
    }else{
        puts("El origen o el destino no corresponden a los nodos definidos en el grafo.\n");
        return has;
    }

    return has;

}

void removeEdge(Graph *g, int source, int destination){
    if(hasEdge(g, source, destination)){
        g->adjacencyMatrix[source][destination] = 0;
        g->adjacencyMatrix[destination][source] = 0;
    }else{
        puts("No se puede eliminar la arista entre los nodos definidos.");
    }
}

void printAdjacencyMatrix(Graph *g){
    printf("----GRAPH-----");
    for(int i=0; i<g->vertices; i++){
        printf("\t[%d]", i);//header
    }
    printf("\n");

    for (int i = 0; i < g -> vertices; i++)
    {
        printf("\t[%d]", i);
        
        for (int j = 0; j < g -> vertices; j++)
            printf("\t%d", g->adjacencyMatrix[i][j]);
            
        printf("\n");
        
    }
    
}

int countEdges(Graph *g){
    int edgeCount = 0;
    for (int i = 0; i < g -> vertices; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if(g -> adjacencyMatrix[i][j] == 1)
                edgeCount++;
        }
        
    }
    return edgeCount;
}

void printIncidenceMatrix(Graph *g){
    printf(" \n ---indicence matrix----");

    int edgeCount = countEdges(g);

    for (int i = 0; i < g -> vertices; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if(g -> adjacencyMatrix[i][j] == 1)
                edgeCount++;
        }
        
    }

    if(edgeCount == 0 ){
        printf("No hay aristas en el grafo");
        return;
    }

    int incidenseMatrix[g -> vertices ][ edgeCount];
    for (int i = 0; i < g -> vertices; i++)
        for (int j = 0; j < g -> vertices; j++)
            incidenseMatrix[i][j] = 0;

    int edgeIndex = 0;

    for (int i = 0; i < g -> vertices; i++)
        for (int j = 0; j < i; j++)
            if( g->adjacencyMatrix[i][j] == 1){
                incidenseMatrix[i][edgeCount] = 1;
                incidenseMatrix[j][edgeCount] = 1;
                edgeIndex++;
            }


    for(int i=0; i< edgeCount; i++){
        printf("\t[%d]", i);//header
    }
    printf("\n");

    for (int i = 0; i < g -> vertices; i++)
    {
        printf("\t[%d]", i);
        
        for (int j = 0; j < edgeCount; j++)
            printf("\t%d", incidenseMatrix[i][j]);
            
        printf("\n");
        
    }
    
    
}

void printCircuitMatrix(Graph *g){
    printf("Print circuit matrix");
    int edgeCount = countEdges(g);
    if(edgeCount == 0){
        printf("No hay aristas en el grafo.");
        return;
    }

    int cycles = edgeCount - g->vertices;

    if(cycles <= 0){
        printf("No fundamental cycles.");
        return;
    }

    int **circuit = (int **)malloc(cycles * sizeof(int *)); // Define Y axis
    for (int i = 0; i < cycles; i++)
        circuit[i] = malloc(edgeCount * sizeof(int)); //Define X axis
    
    for (int i = 0; i < cycles; i++)
        for (int j = 0; j < edgeCount; j++)
            circuit[i][j];

    int cycleIndex = 0;
    int edgeIndex;
    int edgelist[edgeCount][2];


    
    for (int i = 0; i < g->vertices && edgeIndex; i++)
    {
        
    }
    
}

void printCutSetMatrix(Graph *g){
    printf("-------CutSet Matrix------\n");
    int edgeCount = countEdges(g);
    if(edgeCount == 0){
        printf("No hay aristas en el grafo.");
        return;
    }

    int cutsets = g->vertices -1;
    int cutsetMatrix[cutsets][edgeCount];
    for (int i = 0; i < cutsets; i++)
        for(int j = 0; j < edgeCount; j++)
            cutsetMatrix[i][j] = 0;
    
}

prinPathMatrix(Graph *g){
    printf("Path Matrix");
    int pathMatrix[g -> vertices][g -> vertices];
    for (int i = 0; i < g -> vertices; i++){
        for (int j = 0; j < g ->vertices; j++)
            if(i == j)
                pathMatrix[i][j] = 1;
            else
                pathMatrix[i][j] = 0;
        
    }

    //Algorithm: Floyd - Warshall
    for(int k = 0; k < g -> vertices ; k++)
        for (int i = 0; i < g -> vertices; i++)
            for (int j = 0; j < g -> vertices; j++)
                if(pathMatrix[i][k] && pathMatrix[k][j])
                    pathMatrix[i][j] = 1;

    for(int i=0; i< g -> vertices ; i++)
        printf("\t[%d]", i);//header
    printf("\n");

    for (int i = 0; i < g->vertices; i++)
    {
        printf("\t[%d]", i);
        
        for (int j = 0; j < g->vertices; j++)
            printf("\t%d", pathMatrix[i][j]);
            
        printf("\n");
        
    }

}

// Tarea, path,l circuito, cortes

int main(){
    int vertices;
    printf("Ingrese cantidad de vertices: ");
    scanf("%d", &vertices); //scanf guarda directamente en la posicion de memoria por eso se la pasa la direccion con & de vertices

    Graph graph = createGraph(vertices);

    addEdge(&graph, 0, 1);
    addEdge(&graph, 0, 2);

    printAdjacencyMatrix(&graph);
    printIncidenceMatrix(&graph);



    return 0;
}