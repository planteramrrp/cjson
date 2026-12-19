#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "json.h"

static char* skip_arr(char* str);

/*
 *	starts at "
 *	ends at "
 */
static char* parse_string(char* str){
	int escaped = 0;

	while(*str){
		str++;
		if(escaped){
			escaped = 0;
			continue;
		}
	
		if(*str == '\\'){
			escaped = 1;
			continue;
		}
	
		if(*str == '"'){
			return str;
		}
	
	};
	return str;
}

static char* skip_ws(char* str){
	while(	*str == ' '
		|| 	*str == '\t'
		|| 	*str == '\r' 
		|| 	*str == '\n'
	) str++;
	
	return str;
}

/*
 * 	ends at character after val
 */
static char* skip_val(char* str){
	while(	*str != ' '
		&& 	*str != '\t'
		&& 	*str != '\r' 
		&& 	*str != '\n'
		&&	*str != '}'
		&&	*str != ']'
		&&	*str != ','
	) str++;
	
	return str;
}

/*
 *	starts at {
 *	ends at }
 */
static char* skip_obj(char* str){
	char* x, *y;

	str++;
	while(str != NULL && *str != '}' && *str)
		str = json_field(str, &x, &y, 0);
	
	return str;
}

/*
 * 	ends at last char of item
 */
static char* skip_item(char* str){
	if(*str == '"')	
		str = parse_string(str);
	else if(*str == '{')
		str = skip_obj(str);
	else if(*str == '[')
		str = skip_arr(str);
	else {
		str = skip_val(str);
		str--;
	}
	
	return str;
}

/*
 * 	starts at [
 * 	ends at ]
 */
static char* skip_arr(char* str){
	str++;

	while(*str){
		str = skip_item(str);
		str++;
		if(!*str) return NULL;

		str = skip_ws(str);
		if(!*str) return NULL;

		if(*str == ']')
			return str;

		str++;								/* skip ,					*/

		str = skip_ws(str);
		if(!*str) return NULL;
	}
}

/*
 *	starts at " of field
 *	ends at " of next
 */
char* json_field(char* text, char** key, char** val, int prep){

	*key = text + 1;						/* set key 					*/

	char* keyend = parse_string(text);		/* parse key 				*/

	if(!*keyend) return NULL;				/* check for end			*/
	if(prep) *keyend = 0;					/* set sentinel				*/

	text = keyend;

	text++;
	if(!*text) return NULL;					/* skip " 					*/

	text = skip_ws(text);					/* skip whitespace 			*/
	if(!*text) return NULL;

	text++;									/* skip : 					*/

	text = skip_ws(text);					/* skip whitespace 			*/
	if(!*text) return NULL;
	
	*val = text;							/* set val					*/

	text = skip_item(text);					/* skip item				*/

	text++;
	if(!*text) return NULL;
	if(*text != ','){
		text = skip_ws(text);				/* skip whitespace 			*/
		if(!*text) return NULL;

		if(*text == '}'){
			if(prep) *text = 0;
			return text;					/* check for end			*/
		}
	}
	if(prep) *text = 0;

	text++;									/* skip comma				*/
	if(!*text) return NULL;
	
	text = skip_ws(text);					/* skip to next "			*/
	if(!*text) return NULL;
	
	return text;
}
