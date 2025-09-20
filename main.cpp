/*********************
Name: Izzy Uhlemann
Final Project: Graphs
Purpose of the file: This is the driver file
for the application.
**********************/

#include "main.h"

int main() {
    /*********************************************
    This function tests each method in the Graph class
    in every possible state, and then runs through each
    method repeatedly at random.

    @return 0 : necessary for driver function
    *********************************************/
    // seed the rand function
    srand(time(NULL));

    // Populate random test data
    int ids[TESTDATASIZE];
    string strs[TESTDATASIZE];

    char buffer[BUFFERSIZE];
    for (int i = 0; i < TESTDATASIZE; i++) {
        ids[i] = rand() % MAXID + 1;
        for (int j = 0; j < BUFFERSIZE - 1; j++) {
            buffer[j] = 'a' + i;
        }
        buffer[BUFFERSIZE - 1] = '\0';
        strs[i] = buffer;
    }

    /******************************
           INITIALIZING GRAPH
    ******************************/

    Graph myGraph;
    Vertex fVertex;
    Edge fEdge;

    /******************************
            TESTING ON EMPTY
    ******************************/

    int randSrc = rand() % TESTDATASIZE;
    int randDest = rand() % TESTDATASIZE;
    int testCount = 0;

    std::cout << "\nTesting each Graph method from empty..." << std::endl;
    for (int i = 0; i < TESTDATASIZE; i++) {
        if (!myGraph.findEdge(ids[randSrc], ids[randDest], &fEdge)) testCount++;
        if (!myGraph.findVertex(ids[randSrc], &fVertex)) testCount++;
        if (myGraph.getSize() == 0) testCount++;
        if (myGraph.isEmpty()) testCount++;
        if (myGraph.addVertex(ids[randSrc], &strs[randSrc])) testCount--;
        if (!myGraph.addEdge(ids[randSrc], ids[randDest])) testCount--;
        if (!myGraph.removeEdge(ids[randSrc], ids[randDest])) testCount--;
        if (myGraph.removeVertex(ids[randSrc])) testCount--;
        randSrc = rand() % TESTDATASIZE;
        randDest = rand() % TESTDATASIZE;
    }

    if (testCount == 0)
        std::cout << "\tSuccess." << std::endl;

    std::cout << "\nDisplaying list... (should print nothing)" << std::endl;
    myGraph.displayList();

    std::cout << "\nClearing list..." << std::endl;
    myGraph.clear();
    if (myGraph.isEmpty())
        std::cout << "\tList empty." << std::endl;

    /******************************
           TESTING METHODS ON
             FILLING GRAPH
    ******************************/

    std::cout << "\nFilling Graph with data and testing..." << std::endl;
    // run addVertex on all data from test
    for (int i = 1; i < TESTDATASIZE+1; i++) {
        if (!myGraph.removeVertex(i)) testCount++;
        if (myGraph.addVertex(i, &strs[i-1])) testCount++;
        if (myGraph.findVertex(i, &fVertex)) testCount++;
        if (myGraph.getSize() != 0) testCount--;
        if (!myGraph.isEmpty()) testCount--;
        if (!myGraph.removeEdge(i, i)) testCount--;
    }

    for (int i = 1; i <= TESTDATASIZE; i++) {
        if (myGraph.addEdge(i%(TESTDATASIZE+1), (i+1)%(TESTDATASIZE+1))) testCount++;
        if (myGraph.findEdge(i%(TESTDATASIZE+1), (i+1)%(TESTDATASIZE+1), &fEdge)) testCount--;
    }

    if (testCount == 0)
        std::cout << "\tSuccess." << std::endl;

    std::cout << "\nDisplaying DFS for Graph..." << std::endl << "\t";
    myGraph.displayDFS();

    /******************************
           TESTING METHODS ON
             EMPTYING GRAPH
    ******************************/

    std::cout << "\nEmptying Graph and testing..." << std::endl;
    // run addVertex on all data from test
    for (int i = 1; i < TESTDATASIZE+1; i++) {
        if (myGraph.getSize() != 0) testCount++;
        if (!myGraph.isEmpty()) testCount++;
        if (!myGraph.addVertex(i, &strs[i-1])) testCount++;
        if (myGraph.removeVertex(i)) testCount--;
        if (!myGraph.findVertex(i, &fVertex)) testCount--;
        if (!myGraph.removeEdge(i, i)) testCount--;
    }

    if (testCount == 0)
        std::cout << "\tSuccess." << std::endl;

    std::cout << "\nDisplaying list... (should print nothing)" << std::endl;
    myGraph.displayList();

    /******************************
            FILLING GRAPH AT
                 RANDOM
    ******************************/

    std::cout << "\nFilling Graph with a set of random vertices..." << std::endl;

    // run addVertex using test data pulled at random
    randSrc = rand() % TESTDATASIZE;
    randDest = rand() % TESTDATASIZE;
    for (int i = 0; i < TESTDATASIZE; i++) {
        myGraph.addVertex(ids[randSrc], &strs[randSrc]);
        randSrc = rand() % TESTDATASIZE;
    }

    std::cout << "\tSuccess." << std::endl;

    /******************************
             FILLING EDGES
    ******************************/

    std::cout << "\nFilling Graph with set of random edges..." << std::endl;

    // run addEdge using two ids pulled from test data at random
    for (int i = 0; i < TESTDATASIZE*2; i++) {
        randSrc = rand() % TESTDATASIZE;
        randDest = rand() % TESTDATASIZE;
        myGraph.addEdge(ids[randSrc], ids[randDest]);
    }

    std::cout << "\tSuccess." << std::endl;

    /******************************
            DISPLAYING GRAPH
    ******************************/

    std::cout << "\nDisplaying adjacency list:" << std::endl;
    myGraph.displayList();

    std::cout << "\nDisplaying DFS for each set of connected vertices in Graph:" << std::endl << "\t";
    myGraph.displayDFS();

    std::cout << "\nDisplaying BFS for each set of connected vertices in Graph:" << std::endl << "\t";
    myGraph.displayBFS();

    while (!myGraph.findVertex(ids[randSrc], &fVertex))
        randSrc = rand() % TESTDATASIZE;
    
    std::cout << "\nDisplaying DFS from random vertex:" << std::endl << "\t";
    myGraph.displayDFS(ids[randSrc]);

    std::cout << "\nDisplaying BFS from random vertex:" << std::endl << "\t";
    myGraph.displayBFS(ids[randSrc]);

    /******************************
          VERTEX/EDGE REMOVAL
    ******************************/

    while (!myGraph.findEdge(ids[randSrc], ids[randDest], &fEdge)) {
        randSrc = rand() % TESTDATASIZE;
        randDest = rand() % TESTDATASIZE;
    }

    std::cout << "\nAttempting to remove edge between ids: " << ids[randSrc] << " and " << ids[randDest] << "..." << std::endl << "\t";
    if (myGraph.removeEdge(ids[randSrc], ids[randDest]))
        std::cout << "Success." << std::endl;
    else
        std::cout << "Couldn't find edge." << std::endl;

    std::cout << "\nAttempting to remove vertex with id: " << ids[randSrc] << "..." << std::endl << "\t";
    if (myGraph.removeVertex(ids[randSrc]))
        std::cout << "Success." << std::endl;
    else
        std::cout << "Couldn't find Vertex." << std::endl;

    std::cout << "\nClearing list..." << std::endl;
    myGraph.clear();
    if (myGraph.isEmpty())
        std::cout << "\tList empty." << std::endl;

    /******************************
          RANDOM STRESS TESTS
    ******************************/
    
    int addVert = 0;
    int addEdge = 0;
    int removeVert = 0;
    int removeEdge = 0;
    int findVert = 0;
    int findEdge = 0;
    int graphEmpty = 0;

    std::cout << "\nStress testing methods..." << std::endl;
    int choice = rand() % TESTCASES + 1;
    for (int i = 0; i < TESTDATASIZE*TESTMULT; i++) {
        randSrc = rand() % TESTDATASIZE;
        randDest = rand() % TESTDATASIZE;
        switch (choice) {
            case 1:
            case 2:
                //addVertex
                if (myGraph.addVertex(ids[randSrc], &strs[randSrc])) {
                    addVert++;
                }
                break;
            case 3:
            case 4:
                //AddEdge
                if (myGraph.addEdge(ids[randSrc], ids[randDest])) {
                    addEdge++;
                }
                break;
            case 5:
                //removeVertex
                if (myGraph.removeVertex(ids[randSrc])) {
                    removeVert++;
                }
                break;
            case 6:
                //removeEdge
                if (myGraph.removeEdge(ids[randSrc], ids[randDest])) {
                    removeEdge++;
                }
                break;
            case 7:
                //findVertex
                if (myGraph.findVertex(ids[randSrc], &fVertex)) {
                    findVert++;
                }
                break;
            case 8:
                //findEdge
                if (myGraph.findEdge(ids[randSrc], ids[randDest], &fEdge)) {
                    findEdge++;
                }
                break;\
            case 9:
                //getSize
                if (myGraph.getSize() == 0) {
                    graphEmpty++;
                }
                break;
            case 10:
                //isEmpty
                if (myGraph.isEmpty()) {
                    graphEmpty++;
                }
                break;
        }
        choice = rand() % TESTCASES + 1;
    }

    std::cout << "\tNumber of cases: " << TESTDATASIZE*TESTMULT << std::endl;

    std::cout << "\n\tVertices added: " << addVert;
    std::cout << "  |  Edges added: " << addEdge << std::endl;
    std::cout << "\tVertices removed: " << removeVert;
    std::cout << "  |  Edges removed: " << removeEdge << std::endl;
    std::cout << "\tTimes vertex found: " << findVert;
    std::cout << "  |  Times edge found: " << findEdge << std::endl;
    std::cout << "\tGraph reported empty: " << graphEmpty << " times." << std::endl;
    std::cout << "\n\tSuccess." << std::endl;

    std::cout << "\nDisplaying adjacency list:" << std::endl;
    myGraph.displayList();

    std::cout << "\nClearing list..." << std::endl;
    myGraph.clear();
    if (myGraph.isEmpty())
        std::cout << "\tList empty." << std::endl;

    std::cout << std::endl;

    return 0;
}
