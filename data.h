/*********************
Name: Izzy Uhlemann
Final Project: Graphs
Purpose of the file: This file, data.h,
defines the data structs needed for the
adjacency list used by the Graph class.
**********************/

#ifndef DATA_H
#define DATA_H

#include "string"
using std::string;

struct Data {
    int id;
    string info;
};

struct Vertex {
    int index;
    Data data;
};

struct Edge {
    Vertex src;
    Vertex dest;
};

#endif /* DATA_H */