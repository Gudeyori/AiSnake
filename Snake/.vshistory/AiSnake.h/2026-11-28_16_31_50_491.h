#pragma once
#include <vector>
#include "Node.h"

/*
	Print the step on each node -> done
	Then expand to DFS
	Animate the tracd path
*/

class AiSnake
{
public:

#define ROWS 20 // 17
#define COLS 40 // 26
#define NODE_SIZE 40

	std::vector<std::vector<Node>> grid; // 2D vector of Nodes

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation


	std::vector<Node*> GetNeighbors(Node* node);

	Node* start;
	Node* end;

	void BFS(Node* start, Node* end);
	void DFS(Node* start, Node* end);
	std::vector<Node*> bfsTracedPath; // the path that BFS found
	std::vector<Node*> dfsTracedPath; // the path that DFS found
	Color BfsColor = Color{ 220, 0, 0, 255 };
	Color DfsColor = Color{ 0, 220, 0, 255 };

};