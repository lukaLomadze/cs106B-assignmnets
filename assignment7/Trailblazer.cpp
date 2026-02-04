/******************************************************************************
 * File: Trailblazer.cpp
 *
 * Implementation of the graph algorithms that comprise the Trailblazer
 * assignment.
 */

#include "Trailblazer.h"
#include "TrailblazerGraphics.h"
#include "TrailblazerTypes.h"
#include "TrailblazerPQueue.h"
#include "random.h"
#include "pqueue.h"
using namespace std;


// This method adds every possible  neighmour locs in queue and generations map
void insertNeighs(Grid<double>& world, Loc& curr,
    TrailblazerPQueue<Loc>& que,
    double costFn(Loc from, Loc to, Grid<double>& world),
    Map<Loc, double>& yellow, Set<Loc>& gray, Set<Loc>& onlyYellow,
    Map<Loc, Loc>& generations, 
    double heuristic(Loc start, Loc end, Grid<double>& world), Loc end) {
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {

            if (world.inBounds(curr.row + i, curr.col + j)) {
                Loc next = makeLoc(curr.row + i, curr.col + j);

                double nextCost = costFn(curr, next,world) + yellow[curr] ;
                if(gray.contains(next)){
                        colorCell(world, next, YELLOW);
                        gray -= next;
                        yellow[next] = nextCost;
                        onlyYellow += next;
                        que.enqueue(next, yellow[next]+heuristic(next, end, world));
                        generations[next] = curr;
                }
                else if(onlyYellow.contains(next)){
                    if (yellow[next] > nextCost) {
                        yellow[next] = nextCost;
                        generations[next] = curr;
                        que.decreaseKey(next,yellow[next] + heuristic(next, end, world));
                    }
                }
            }
        }
    }
}
// this method makes all the locs and add them in the set of grey locs
void getLocs(Set<Loc>& gray, Grid<double>& world) {
    for (int i = 0; i < world.nRows; i++) {
        for (int j = 0; j < world.nCols; j++) {
            gray += makeLoc(i, j);
        }
    }
}
// this method makes path from map
void makePath(Loc start, Loc end, Vector<Loc>& path, Map<Loc, Loc>& generations ){
    if (end != start &&!generations.containsKey(end))error("There is no path!");
    Loc parent = generations[end];
    path.add(end);
    if (end != start) {
        while (parent != start) {
            path.add(parent);
            parent = generations[parent];
        }
    }
    path.add(start);
    for (int i = 0; i < path.size() / 2; i++) {
        swap(path[i], path[path.size() - 1 - i]);
    
    }
}
// This method get parents for locs that are from start to end
void getGenerations(Loc& start,Loc& end,
    Grid<double>& world, Map<Loc, Loc>& generations,
    double costFn(Loc from, Loc to, Grid<double>& world),
    double heuristic(Loc start, Loc end, Grid<double>& world)) {
    // There are all the locs in this set
    Set<Loc> gray;
    getLocs(gray, world);
    // This set contains only yellow points at any moment
    Set<Loc> onlyYellow;
    // This map contains every green and yellow locs and the cost from the satart loc
    Map<Loc, double> yellow;
    yellow[start] = 0.0;
    TrailblazerPQueue<Loc> que;
    que.enqueue(start, heuristic(start,end,world));
    colorCell(world, start, YELLOW);
    onlyYellow += start;
    while (!que.isEmpty()) {
        Loc curr = que.dequeueMin();
        colorCell(world, curr, GREEN);
        onlyYellow -= curr;
        if (curr == end)break;
        insertNeighs(world, curr, que, costFn, yellow, gray,onlyYellow, generations, heuristic, end);
    }
}
/* Function: shortestPath
 * 
 * Finds the shortest path between the locations given by start and end in the
 * specified world.	 The cost of moving from one edge to the next is specified
 * by the given cost function.	The resulting path is then returned as a
 * Vector<Loc> containing the locations to visit in the order in which they
 * would be visited.	If no path is found, this function should report an
 * error.
 *
 * In Part Two of this assignment, you will need to add an additional parameter
 * to this function that represents the heuristic to use while performing the
 * search.  Make sure to update both this implementation prototype and the
 * function prototype in Trailblazer.h.
 */
Vector<Loc> shortestPath(Loc start, Loc end,
             Grid<double>& world,
             double costFn(Loc from, Loc to, Grid<double>& world),
             double heuristic(Loc start, Loc end, Grid<double>& world)) {
    // This vector is for Final path
    Vector<Loc> path;
    // This map remembers parent for each loc
    Map<Loc, Loc> generations;
    getGenerations(start, end,world,generations, costFn, heuristic);
    makePath(start, end, path, generations);
    return path;
}

// this kruskul method returns final set of edges.
Set<Edge>  kruskal(Grid<Set<Loc>*>& maze, PriorityQueue<Edge>& que) {
    Set<Edge>edges;
    int clusters = maze.nCols * maze.nRows;
    while (edges.size()!=clusters-1){
            Edge curr = que.dequeue();
            Set<Loc>* startset = maze[curr.start.row][curr.start.col];
            Set<Loc>* endset = maze[curr.end.row][curr.end.col];
            if (startset != endset) {
                if (startset->size() < endset->size())swap(startset, endset);
                edges.add(curr);
                (*startset) += (*endset);
                for (Loc i : *endset) {
                    maze[i.row][i.col] = startset;
                }
                delete endset;
            }
    }
    return edges;
}
// This method makes and adds all edges in queue
void  getedges(Grid<Set<Loc>*>& maze, PriorityQueue<Edge>& que, int i, int j) {
    Edge newEdge;
    if (j + 1 < maze.nCols) {
        newEdge = makeEdge(maze[i][j]->first(), maze[i][j + 1]->first());
        que.enqueue(newEdge, randomReal(0, 1)); 
    }
    if (i + 1 < maze.nRows) {
        newEdge = makeEdge(maze[i][j]->first(), maze[i+1][j]->first());
        que.enqueue(newEdge, randomReal(0, 1));
    }
}
// this method fills clusters with one loc, and adds edges in queue
void fillMaze(Grid<Set<Loc>*>& maze, PriorityQueue<Edge>& que) {
    for (int i = 0; i < maze.nRows; i++) {
        for (int j = 0; j < maze.nCols; j++) {
            maze[i][j] = new Set<Loc>;
            maze[i][j]->add(makeLoc(i, j));
        }
    }
    for (int i = 0; i < maze.nRows; i++) {
        for (int j = 0; j < maze.nCols; j++) {
            getedges(maze, que, i, j);
        }
    }
}

Set<Edge> createMaze(int numRows, int numCols) {
    // in this grid each setptr points to clusters
    Grid<Set<Loc>* > maze(numRows, numCols);
    PriorityQueue<Edge> que;
    fillMaze(maze, que);
    Set<Edge>edges =  kruskal(maze, que);
    return edges;
}
