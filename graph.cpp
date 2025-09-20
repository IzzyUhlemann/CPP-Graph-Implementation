#include "graph.h"
/*********************
Name: Izzy Uhlemann
Final Project: Graphs
Purpose of the file: This file, bintree.cpp,
implements the methods used by the Graph class.
**********************/

Graph::Graph() {
    /*********************************************
    Default constructor. Doesn't need to do
    anything.
    *********************************************/
}

int Graph::getSize() {
    /*********************************************
    Returns the number of vertices in the Graph.

    @return adjList.size() : Size of adjacency list
    *********************************************/
    return adjList.size();
}

bool Graph::findVertex(int id, Vertex *outVertex) {
    /*********************************************
    Finds vertex in Graph based on id, returning
    true if found, and assigning vertex to an out
    parameter. Assigns -1 to out param if
    not found.

    @param id : id of Vertex to search for
    @param outVertex : out param to store vertex

    @return bFound : success/failure state
    *********************************************/
    bool bFound = false;
    outVertex->data.id = -1;
    outVertex->index = -1;

    for (int i = 0; outVertex->index == -1 && i < adjList.size(); i++) { // Find vertex based on arbitrary id value
        if (adjList[i][0].id == id) {
            outVertex->data = adjList[i][0];
            outVertex->index = i;
            bFound = true;
        }
    }

    return bFound;
}

bool Graph::findEdge(int srcId, int destId, Edge *outEdge) {
    /*********************************************
    Finds edge in Graph using linear search based
    on ids, returning true if found, and assigning
    edge to an out parameter. Assigns -1 to out 
    param index if not found.

    @param srcId : id of source Vertex to search for
    @param destId : id of destination vertex
    @param outEdge : out param to store edge

    @return bFound : success/failure state
    *********************************************/
    bool bFound = false;

    findVertexPair(srcId, destId, outEdge); // Find vertices associated with ids
    if (outEdge->dest.index >= 0 && outEdge->src.index >= 0) { // If our info is valid, check to see whether edge exists
        for (int i = 0; i < adjList[outEdge->src.index].size(); i++) {
            if (adjList[outEdge->src.index][i].id == outEdge->dest.data.id)
                bFound = true;
        }
    }

    return bFound;
}

bool Graph::findVertexPair(int srcId, int destId, Edge *outEdge) {
    /*********************************************
    Private method used to find a pair of vertices
    using linear search based on ids. Returns true
    if found, and sets out param to edge containing
    both vertices

    @param srcId : id of source Vertex to search for
    @param destId : id of destination vertex
    @param outEdge : out param to store edge

    @return bFound : success/failure state
    *********************************************/
    bool bFound = false;
    outEdge->src.index = -1;
    outEdge->dest.index = -1;

    // Find edge vertices based on id values & stop if edges are found
    for (int i = 0; (outEdge->src.index == -1 || outEdge->dest.index == -1) && i < adjList.size(); i++) {
        if (adjList[i][0].id == srcId) {
            outEdge->src.data = adjList[i][0];
            outEdge->src.index = i;
        } else if (adjList[i][0].id == destId) {
            outEdge->dest.data = adjList[i][0];
            outEdge->dest.index = i;
        }
    }
    if (outEdge->src.index >= 0 && outEdge->dest.index >= 0) // validate that we found vertices
        bFound = true;

    return bFound;
}

void Graph::displayList() {
    /*********************************************
    Method used to display all entries in adjacency
    list.
    *********************************************/
    for (int i = 0; i < adjList.size(); i++) {
        std::cout << "\tindex " << i << ": (" << adjList[i][0].id << ", " << adjList[i][0].info << ")";
        for (int j = 1; j < adjList[i].size(); j++) {
            std::cout << " -> (" << adjList[i][j].id << ", " << adjList[i][j].info << ")";
        }
        std::cout << std::endl;
    }
}

void Graph::displayDFS(int id) {
    /*********************************************
    Method used to display a depth first search
    starting at a given vertex's id (defaults to
    searching each unvisited vertex in Graph).

    @param id : id to do DFS from (default -1)
    *********************************************/
    vector<bool> bVisited(adjList.size(), false);
    Vertex nextVertex;

    if (id == -1) { // default
        for (int i = 0; i < adjList.size(); i++) {
            if (bVisited[i] == false) {
                std::cout << "index " << i << ": ";
                displayDFS(i, &nextVertex, bVisited);
                std::cout << std::endl << "\t";
            }
        }
    } else if (findVertex(id, &nextVertex)) { // display from given vertex
        std::cout << "index " << nextVertex.index << ": ";
        displayDFS(nextVertex.index, &nextVertex, bVisited);
        std::cout << std::endl << "\t";
    } else {
        std::cout << "No vertex found with id " << id << "!" << std::endl;
    }
}

void Graph::displayDFS(int i, Vertex *nextVertex, vector<bool> &bVisited) {
    /*********************************************
    Private method used to recurse through adjacency
    list, displaying information as it goes.

    @param id : id to do DFS from
    @param nextVertex : next vertex to recurse into
    @param bVisited : vector to track visited vertices
    *********************************************/
    bVisited[i] = true;

    std::cout << "(" << adjList[i][0].id << ", " << adjList[i][0].info << ")";

    for (int j = 0; j < adjList[i].size(); j++) { // search for first unvisited vertex
        findVertex(adjList[i][j].id, nextVertex);
        if (bVisited[nextVertex->index] == false) {
            std::cout << " -> ";
            displayDFS(nextVertex->index, nextVertex, bVisited); // visit next vertex
        }
    }
}

void Graph::displayBFS(int id) {
    /*********************************************
    Method used to display a breadth first search
    starting at a given vertex's id (defaults to
    searching each unvisited vertex in Graph).

    @param id : id to do BFS from (default -1)
    *********************************************/
    vector<bool> bVisited(adjList.size(), false);
    queue<Vertex> queue;
    Vertex curVertex;

    if (id == -1) { // default
        for (int i = 0; i < adjList.size(); i++) {
            if (bVisited[i] == false) {
                std::cout << "index " << i << ": ";
                displayBFS(i, &curVertex, bVisited, queue);
                std::cout << std::endl << "\t";
            }
        }
    } else if (findVertex(id, &curVertex)) { // display from given vertex
        std::cout << "index " << curVertex.index << ": ";
        displayBFS(curVertex.index, &curVertex, bVisited, queue);
        std::cout << std::endl << "\t";
    } else {
        std::cout << "No vertex found with id " << id << "!" << std::endl;
    }
}

void Graph::displayBFS(int i, Vertex *curVertex, vector<bool> &bVisited, queue<Vertex> &queue) {
    /*********************************************
    Private method used to display BFS search from
    given id.

    @param id : id to do BFS from
    @param nextVertex : next vertex to visit
    @param bVisited : vector to track visited vertices
    @param queue : queue of vertices to visit next
    *********************************************/
    Vertex nextVertex;

    findVertex(adjList[i][0].id, curVertex);
    bVisited[i] = true;
    queue.push(*curVertex);
    while (!queue.empty()) {
        *curVertex = queue.front();
        queue.pop();
        std::cout << "(" << curVertex->data.id << ", " << curVertex->data.info << ")";
        for (int j = 0; j < adjList[curVertex->index].size(); j++) { // Add each connected, unvisited vertex to queue
            findVertex(adjList[curVertex->index][j].id, &nextVertex);
            if (bVisited[nextVertex.index] == false) {
                bVisited[nextVertex.index] = true;
                queue.push(nextVertex);
            }
        }
        if (queue.size() > 0)
            std::cout << " -> ";
    }
}

bool Graph::isEmpty() {
    /*********************************************
    Method used to check whether adjacency list is
    empty. Simply compares vector size to 0.

    @return adjList.size() == 0 : empty true/false
    *********************************************/
    return adjList.size() == 0;
}

bool Graph::addVertex(int id, string *info) {
    /*********************************************
    Method used to add a vertex to the Graph. Must
    use positive, nonzero integer id and non-empty
    string.

    @param id : id to use for vertex
    @param info : string stored in vertex

    @return bAdded : success/failure state
    *********************************************/
    bool bAdded = false;
    Vertex newVertex;

    // if id and string are valid, and vertex is not duplicate
    if (id > 0 && *info != "" && !findVertex(id, &newVertex)) {
        newVertex.data.info = *info;
        newVertex.data.id = id;
        adjList.push_back(vector<Data>(1, newVertex.data));
        bAdded = true;
    }

    return bAdded;
}

bool Graph::addEdge(int srcId, int destId) {
    /*********************************************
    Method used to add an edge to the Graph. Takes
    ids of two existing vertices and adds connection
    between both.

    @param srcId : id of source vertex
    @param destId : id of dest vertex

    @return bAdded : success/failure state
    *********************************************/
    bool bAdded = false;
    Edge newEdge;

    // If edge doesn't already exist, and vertices exist for given ids
    if (!findEdge(srcId, destId, &newEdge) && newEdge.src.index >= 0 && newEdge.dest.index >= 0) {
        adjList[newEdge.dest.index].push_back(adjList[newEdge.src.index][0]);
        adjList[newEdge.src.index].push_back(adjList[newEdge.dest.index][0]);
        bAdded = true;
    }

    return bAdded;
}

bool Graph::removeVertex(int id) {
    /*********************************************
    Method used to remove a vertex from the Graph.
    Erases vertex from adjList before doing a
    linear search through Graph to erase invalid edges.

    @param id : id of vertex to remove

    @return bRemoved : success/failure state
    *********************************************/
    bool bRemoved = false;
    Vertex rVertex;
    Edge rEdge;

    // If vertex exists, erase and do linear search through graph to delete invalid edges
    if (findVertex(id, &rVertex)) {
        adjList.erase(adjList.begin() + rVertex.index);
        for (int i = 0; i < adjList.size(); i++) {
            for (int j = 0; j < adjList[i].size(); j++) {
                if (adjList[i][j].id == id)
                    adjList[i].erase(adjList[i].begin() + j);
            }
        }
        bRemoved = true;
    }

    return bRemoved;
}   

bool Graph::removeEdge(int srcId, int destId) {
    /*********************************************
    Method used to remove an edge from the Graph.
    Checks to ensure both vertices exist before
    doing linear search through both vertices to
    remove edge using given ids.

    @param srcId : id of source vertex
    @param destId : id of dest vertex

    @return bRemoved : success/failure state
    *********************************************/
    bool bRemoved = false;
    Edge rEdge;

    // If edge exists, linear search through both vertices and erase connection
    if (findVertexPair(srcId, destId, &rEdge)) {
        for (int i = 0; i < adjList[rEdge.src.index].size(); i++) {
            if (adjList[rEdge.src.index][i].id == rEdge.dest.data.id) {
                adjList[rEdge.src.index].erase(adjList[rEdge.src.index].begin() + i);
                bRemoved = true;    // If we find one side of edge, we know other side exists
            }
        }
        for (int i = 0; i < adjList[rEdge.dest.index].size(); i++) {
            if (adjList[rEdge.dest.index][i].id == rEdge.src.data.id)
                adjList[rEdge.dest.index].erase(adjList[rEdge.dest.index].begin() + i);
        }
    }

    return bRemoved;
}

void Graph::clear() {
    /*********************************************
    Method used to clear adjacency list. Simply
    calls the vertex clear method.
    *********************************************/
    adjList.clear();
}