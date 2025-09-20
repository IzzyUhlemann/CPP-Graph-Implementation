/*********************
Name: Izzy Uhlemann
Final Project: Graphs
Purpose of the file: This file, graph.h,
defines the Graph class and its methods.
**********************/

#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <queue>
#include "data.h"

using std::string;
using std::vector;
using std::queue;

class Graph {
    /*********************************************
    This class defines a graph with one default
    constructor that takes no arguments.

    @attrib adjList : 2D vector adjacency list
    *********************************************/

public:
    /**********************
    Constructor/Destructor
    ***********************/
    Graph();

    /**********************
    Getters/Accessors
    ***********************/
    int getSize();
    bool findVertex(int, Vertex*);
    bool findEdge(int, int, Edge*);
    bool isEmpty();
    void displayList();
    void displayDFS(int=-1);
    void displayBFS(int=-1);

    /**********************
    Setters/Mutators
    ***********************/
    bool addVertex(int, string*);
    bool addEdge(int, int);
    bool removeVertex(int);
    bool removeEdge(int, int);
    void clear();

private:
    /**********************
    Getters/Accessors
    ***********************/
    void displayDFS(int, Vertex*, vector<bool> &);
    void displayBFS(int, Vertex*, vector<bool> &, queue<Vertex> &);
    bool findVertexPair(int, int, Edge*);

    vector<vector<Data>> adjList;
};

#endif /* GRAPH_H */