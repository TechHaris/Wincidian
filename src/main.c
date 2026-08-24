#include <stdint.h>  /* Provides platform independent specific sized integer data types */

/*
	To-do: Replace all this code with better code. This repository should 
	be focused on the Windows Application, not the JSON Canvas parser 
	implimentation. This has been split into a seperate library. 
*/

struct WINC_File_Node_Contents
{
	char*       Path;
	char*       Subpath;
};

struct Link_Node
{
	struct Node Properties;
	char*       URL;
};

struct Group_Node
{
	struct Node           Properties;
	enum Background_Style Style;
	char*                 Label;
	char*                 Background_Path;
};

struct Edge
{
	uint64_t            Identifier;
	uint64_t            Node_Origin;
	uint64_t            Node_Destination;
	enum Side           Side_Origin;
	enum Side           Side_Destination;
	enum Endpoint_Style Origin_Endpoint_Style;
	enum Endpoint_Style Destination_Endpoint_Style;
	char*               Colour;
	char*               Label;
	
};

int main(void)
{
	return 0;
}
