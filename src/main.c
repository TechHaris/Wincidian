#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "jsmn.h"

typedef enum
{
	NODE_TEXT,
	NODE_FILE,
	NODE_LINK,
	NODE_GROUP
} Node_Type;
/*
enum Side
{
	TOP,
	BOTTOM,
	LEFT,
	RIGHT
};
*/
typedef enum
{
	COVER,
	RATIO,
	REPEAT
} Background_Style;
/*
enum Endpoint_Style
{
	NONE,
	ARROW
};
*/

// Should never be called directly!!!
struct Node
{
	uint64_t       Identifier;
	int            Position_x;
	int            Position_Y;
	int            Width;
	int            Height;
	uint32_t       Colour;
};

typedef struct
{
	struct Node Properties;
	char* Text;
} Text_Node;

typedef struct
{
	struct Node Properties;
	char* Path;
	char* Subpath;
} File_Node;

typedef struct
{
	struct Node Properties;
	char* URL;
} Link_Node;

typedef struct
{
	struct Node Properties;
	Background_Style Style;
	char* Label;
	char* Background_Path;
} Group_Node;

/*
struct Edge
{
	uint64_t            Edge_Identifier;
	uint64_t            Edge_Node_Origin;
	uint64_t            Edge_Node_Destination;
	enum Side           Edge_Side_Origin;
	enum Side           Edge_Side_Destination;
	enum Endpoint_Style Edge_Origin_Endpoint_Style;
	enum Endpoint_Style Edge_Destination_Endpoint_Style;
	char                Edge_Colour[];
	char                Edge_Label[];
	
};
*/

Text_Node* Create_Text_Node(uint64_t Identifier, 
							int      Position_X, 
							int      Position_Y, 
							int      Width, 
							int      Height, 
							uint32_t Colour,
							char     Text[])
{
	Text_Node* New_Text_Node = (Text_Node*)malloc(sizeof(Text_Node));
	
	New_Text_Node.Properties.Identifier = Identifier;
	New_Text_Node.Properties.Position_X = Position_X;
	New_Text_Node.Properties.Position_Y = Position_Y;
	New_Text_Node.Properties.Width = Width;
	New_Text_Node.Properties.Height = Height;
	New_text_Node.Properties.Colour = Colour;
	
	New_Text_Node.Text = &Text;
	
	return New_Text_Node;
}

File_Node* Create_File_Node(uint64_t Identifier,
							int      Position_X,
							int      Position_Y,
							int      Width,
							int      Height,
							uint32_t Colour,
							char     Path[],
							char     Subpath[])
{
	File_Node* New_File_Node = (File_Node*)malloc(sizeof(File_Node));
	
	New_File_Node.Properties.Identifier = Identifier;
	New_File_Node.Properties.Position_X = Position_X;
	New_File_Node.Properties.Position_Y = Position_Y;
	New_File_Node.Properties.Width      = Width;
	New_File_Node.Properties.Height     = Height;
	New_File_Node.Properties.Colour     = Colour;
	
	New_File_Node.Path                  = &Path;
	New_File_Node.Subpath               = &Subpath;
	
	return New_File_Node;
}

Link_Node* Create_Link_Node(uint64_t Identifier,
							int      Position_X,
							int      Position_Y,
							int      Width,
							int      Height,
							uint32_t Colour,
							char     URL[])
{
	Link_Node* New_Link_Node = (Link_Node*)malloc(sizeof(Link_Node));
	
	New_Link_Node.Properties.Identifier = Identifier;
	New_Link_Node.Properties.Position_X = Position_X;
	New_Link_Node.Properties.Position_Y = Position_Y;
	New_Link_Node.Properties.Width      = Width;
	New_Link_Node.Properties.Height     = Height;
	New_Link_Node.Properties.Colour     = Colour;
	
	New_Link_Node.URL                   = &URL;
	
	return New_Link_Node;
}

Group_Node* Create_Group_Node(uint64_t Identifier,
							  int      Position_X,
							  int      Position_Y,
							  int      Width,
							  int      Height,
							  uint32_t Colour,
							  Background_Style Background_Style,
							  char Label[],
							  char Background_Path[])
{
	
}

int Destroy_Node(void* Node_Address) // Not portable
{
	free(Node_Address);
	Node_Address = NULL;
	return 0;
}

void Print_JSON_Information(jsmntok_t Input_Tokens[], int Token_Number)
{
	// All output strings are fewer than 10 characters
	char Token_Type[10]; 
	
	switch (Input_Tokens[Token_Number].type)
	{
		case JSMN_UNDEFINED:
			snprintf(Token_Type, 10, "%s", "Undefined");
			break;
		case JSMN_OBJECT:
			snprintf(Token_Type, 10, "%s", "Object");
			break;
		case JSMN_ARRAY:
			snprintf(Token_Type, 10, "%s", "Array");
			break;
		case JSMN_STRING:
			snprintf(Token_Type, 10, "%s", "String");
			break;
		case JSMN_PRIMITIVE:
			snprintf(Token_Type, 10, "%s", "Primitive");
			break;
		default:
			snprintf(Token_Type, 10, "%s", "Invalid");
	}
	
	printf( "Number: %d\n"
			"Type:   %s\n"
			"Start:  %d\n"
			"End:    %d\n"
			"Size:   %d\n\n", 
			Token_Number,
			Token_Type, 
			Input_Tokens[Token_Number].start, 
			Input_Tokens[Token_Number].end, 
			Input_Tokens[Token_Number].size);
}

size_t Find_File_Length(char File_Name[])
{
	/*
		Safe to assume that no file size 
		will ever reach size_t integer limit.
	*/
	
	FILE* File_Pointer = fopen(File_Name, "r");
	
	if (File_Pointer == NULL || fseek(File_Pointer, 0, SEEK_END) < 0)
	{
		fclose(File_Pointer);
		printf("Error: File Read Failed\n");
		//return -1;
		exit(1);
	}
	
	size_t File_Size = ftell(File_Pointer);
	fclose(File_Pointer);
	printf("File size: %zu bytes\n", File_Size);
	return File_Size;
}

char* Extract_Substring_Between_Indexes(char* Input_String, 
										int   Start_Index,
										int   End_Index)
{
	// +1 to accomodate null terminator
	char* Output_String = malloc((End_Index - Start_Index) + 1);
	strncpy(Output_String, Input_String + Start_Index, End_Index - Start_Index);
	return Output_String;
}

uint64_t Generate_Random_Identifier()
{
	return rand();
}

int main(void)
{
	/*
		When reading tokens, the first token
		is always the parent object. 
		
		The second token is always the string literal "nodes". 
	*/
	
	/*
		1. Read File
		
		LINE_MAX_LENGTH is a magic number, it is entirely arbitrary. 
		This should be changed later. 
	*/
	
	const int MAX_LINE_LENGTH = 1000;
	
	char File_Contents[Find_File_Length(File_Name)];
	char Read_String[MAX_LINE_LENGTH];
	FILE* File_Pointer;
	
	char File_Name[] = "Other canvas.canvas";
	File_Pointer = fopen(File_Name, "r");
	
	if (File_Pointer != NULL)
	{
		while(fgets(Read_String, 1000, File_Pointer))
		{
			strcat(File_Contents, Read_String);
		}
	}
	else
	{
		printf("Error: Non-existent file or null pointer\n");
	}
	
	fclose(File_Pointer);
		
	/*
		2. Parse JSON. 
		
		Tokens represent each object in a json string. 
		There is a dynamic amount of tokens (good). 
		
		When reading tokens, the first token is always the parent object. 
		The following assumptions can be made:
			- The parent object contains exactly two key-value pairs, 
			  nodes and edges
			- The order of these children is not defined in the
			  JSON Canvas specification. 
			- The number of key-value pairs in each node object is
			  variable and may be subject to change. 
			- The order of the children of each node object is not
			  defined in the spec
	*/
	
	bool JSON_Information_Printed = false;
	
	jsmn_parser JSON_Parser;
	jsmn_init(&JSON_Parser);
	
	int Required_JSON_Tokens = jsmn_parse(&JSON_Parser, 
										  File_Contents, 
										  strlen(File_Contents), 
										  NULL, 
										  100); // Magic number. 
	
	printf("Required JSON Tokens: %d\n", Required_JSON_Tokens);
	
	// Parser reinitialised to avoid garbage data. 
	jsmntok_t JSON_Tokens[Required_JSON_Tokens];
	jsmn_init(&JSON_Parser);
	
	int Used_JSON_Tokens = jsmn_parse(&JSON_Parser, 
									  File_Contents, 
									  strlen(File_Contents), 
									  JSON_Tokens, 
									  Required_JSON_Tokens);
	
	printf("Used JSON Tokens: %d\n", Used_JSON_Tokens);
	
	if (Used_JSON_Tokens < 0)
	{
		printf("Error: ");
		
		switch (Used_JSON_Tokens)
		{
			case -1:
				printf("Not enough tokens");
				break;
			case -2:
				printf("Invalid character in file, or corrupt string");
				break;
			case -3:
				printf("Incomplete string or file");
				break;
		}
		
		exit(1);
	}
	
	for (int i = 0; i < Used_JSON_Tokens; i++)
	{
		if (JSON_Information_Printed)
		{
			Print_JSON_Information(JSON_Tokens, i);
		}
	}
	
	/*
		3. Create and assign Node and Edge objects
		
		This is the most inefficient part of the program. 
	*/
	
	const int      DEFAULT_NODE_POSITION_X = 0;
	const int      DEFAULT_NODE_POSITION_Y = 0;
	const int      DEFAULT_NODE_WIDTH      = 320;
	const int      DEFAULT_NODE_HEIGHT     = 240;
	const uint32_t DEFAULT_NODE_COLOUR     = 0xFF000000;
	
	char* Token_1_Contents = Extract_Substring_Between_Indexes(File_Contents, 
														 JSON_Tokens[1].start, 
														 JSON_Tokens[1].end);
	
	if (strcmp(Token_1_Contents, "nodes"))
	{
		printf("Processing Nodes . . .\n\n");
		free(Token_1_Contents);
		
		//const int JSON_NODES_STRING_TOKEN = 1;
		const int JSON_NODES_ARRAY_TOKEN = 2;
		const int JSON_NODES_FIRST_NODE = JSON_NODES_ARRAY_TOKEN + 1;
		
		/*
			i starts at the first node object. 
			
			i is then iterated by Increment_Size amount, which is 
			determined by the number of key-value pairs contained 
			within the object, a value that is variable. 
			
			Each value of increment_Size is then added to 
			Max_Value_Buffer, a variable that allows the iteration 
			condition to increase as more tokens are discovered. 
		*/
		
		// My mind is cursed with        recurring visions. 
		char JSON_Node_Field_Names[6][7] = {"id",
											"type",
											"x",
											"y",
											"width",
											"height",
											"color"};
		
		// Can't use these without initialisation first. 
		int Increment_Size = 0;
		int Max_Value_Buffer = 0;
		
		// Iterate over JSON node objects
		for (int i = 0; i < JSON_Tokens[JSON_NODES_ARRAY_TOKEN].size + Max_Value_Buffer; i += Increment_Size)
		{
			const int JSON_NODES_CURRENT_NODE = i + JSON_NODES_FIRST_NODE;
			
			Increment_Size = JSON_Tokens[JSON_NODES_CURRENT_NODE].size;
			Max_Value_Bufer += Increment_Size;
			
			uint64_t Node_Identifier_Buffer;
			enum Contents_Type Node_Contents_Type_Buffer;
			int Node_Position_X_Buffer;
			int Node_Position_Y_Buffer;
			int Node_Width_Buffer;
			int Node_Height_Buffer;
			int Node_Colour_Buffer;
			
			// Iterate over JSON node attributes
			for (int j = i + 1; j < i + 1 + (Increment_Size * 2); j += 2)
			{
				if (strcmp(Extract_Substring_Between_Indexes(File_Contents, JSON_Tokens[j].start, JSON_Tokens[j].end), "id"))
				{
					// Assumes that the ID must be a Hexadecimal number. 
					Node_Identifier_Buffer = strtoull(Extract_Substring_Between_Indexes(), NULL, 16);
				}
			}
		}
	}
	else if (strcmp(Token_1_Contents, "edges"))
	{
		printf("edges token");
		free(Token_1_Contents);
		
		//const int JSON_EDGES_STRING_TOKEN = 1;
		//const int JSON_NODES_ARRAY_TOKEN = 2;
	}
	else
	{
		printf("Error: Invalid Canvas");
	}
	
	return 0;
}
/*
	Notes:
	use strtoull() to convert hex string to uint64_t. 
	change all char arrays in structs to char pointers. 
	create instantiators and destroyers for structs. 
	related to above, assign nodes and edges on heap, not stack. 
	unit tests. 
	replace the large if statement with function pointers
	reduce number of indentations to max 4
	use uint32_t for hex codes. RGBA (alpha always FF) 
*/