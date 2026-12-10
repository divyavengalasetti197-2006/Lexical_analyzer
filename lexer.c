#include<stdio.h>
#include<ctype.h>
#include<string.h>


int is_special(char ch)
{
	if(ch=='('|| ch== ')' || ch=='{' || ch=='}' || ch=='[' || ch==']' || ch==';' || ch==',')
	{
		return 1;
	}
	return 0;
}
int is_operator(char ch)
{
	if(ch=='+' || ch=='-' || ch=='*' || ch=='/' || ch=='%' || ch=='=' || ch=='<' || ch=='>' ||
			ch=='!' || ch=='&' || ch=='|')
	{
		return 1;
	}
	return 0;
}
int is_keyword(char *word)
{
	char *keywords[]={
		"auto","break","case","char","const",
		"continue","default","do","double","else",
		"enum","extern","float","for","goto",
		"if","int","long","register","return",
		"short","signed","sizeof","static","struct",
		"switch","typedef","union","unsigned","void",
		"volatile","while"
	};
	int i;
	for(i=0;i<32;i++)
	{
		if(strcmp(word,keywords[i])==0)
			return 1;
	}
	return 0;
}
int is_identifier(char *word)
{
	int i;
	if(!(isalpha(word[0]) || word[0]=='_'))
		return 0;
	for(i=1;word[i]!='\0';i++)
	{
		if(!(isalnum(word[i]) || word[i] == '_'))
			return 0;
	}
	return 1;
}
int is_integer(char *word)
{
	int i;
	if(word[0]=='\0')
		return 0;
	for(i=0;word[i]!='\0';i++)
	{
		if(!isdigit(word[i]))
			return 0;
	}
	return 1;
}
int is_binary(char *word)
{
	int i;
	if(word[0]!='0' || (word[1] != 'b' && word[1] != 'B'))
		return 0;
	if(word[2]=='\0')
	{
		printf("ERROR: Binary number has no digits: %s\n",word);
			return -1;
	}
	for(i=2;word[i]!='\0';i++)
	{
		if(word[i]!='0' && word[i]!='1')
			return -1;
	}
	return 1;
}
int is_octal(char *word)
{
	int i;
	if(word[0]!='0'|| word[1]=='\0')
		return 0;
	if(word[1]=='b' || word[1]=='B' ||
			word[1]=='x' || word[1]=='X')
		return 0;
	for(i=1;word[i]!='\0';i++)
	{
		if(word[i]<'0'||word[i]>'7')
			return -1;
	}
	return 1;
}
int is_hexadecimal(char *word)
{
	int i;
	if(word[0]!='0' ||
			(word[1]!='x' && word[1]!='X'))
		return 0;
	if(word[2]=='\0')
	{
		printf("ERROR: Hexadecimal number has no digits: %s\n",word);
		return -1;
	}
	for(i=2;word[i]!='\0';i++)
	{
		if(!((word[i]>='0' && word[i]<='9')||
					(word[i]>='a' && word[i]<='f')||
					(word[i]>='A' && word[i]<='F')))
		{
			return -1;
		}
	}
	return 1;
}
int is_invalid_decimal(char *word)
{
	int i;
	if(!isdigit(word[0]))
		return 0;
	for(i=1;word[i]!='\0';i++)
	{
		if(isalpha(word[i]))
			return 1;
	}
	return 0;
}
int is_invalid_identifier(char *word)
{
	int i;
	if(!isdigit(word[0]))
		return 0;
	for(i=1;word[i]!='\0';i++)
	{
		if(isalpha(word[i])||word[i]=='_')
			return 1;
	}

	return 0;
}
void check_token(char *word,int *datatype)
{
	int result;
	/*check variable after datatype*/
	if(*datatype==1)
	{
		if(!is_identifier(word))
		{
			if(isdigit(word[0]))
			{
				printf("ERROR: Variable should not start with a number: %s\n",word);
				*datatype=0;
				return;
			}
		}
		*datatype=0;
	}
			
	/*binary*/
	result=is_binary(word);
	if(result==-1)
	{
		printf("ERROR: Invalid binary number: %s\n",word);
		return;
	}
	if(result==1)
	{
		printf("Binary constant: %s\n",word);
		return;
	}

	/*Hexadecimal*/
	result=is_hexadecimal(word);
	if(result==-1)
	{
		printf("ERROR: Invalid hexadecimal number: %s\n",word);
		return;
	}
	if(result==1)
	{
		printf("Hexadecimal constant: %s\n",word);
		return;
	}

	/*keyword*/
	if(is_keyword(word))
	{
		printf("Keyword: %s\n",word);
		if(strcmp(word,"int")==0||
			strcmp(word,"char")==0||
				strcmp(word,"float")==0||
				strcmp(word,"double")==0)
				{
					*datatype=1;
				}
		return;
	}

	/*Identifier*/
	if(is_identifier(word))
	{
		printf("Identifier: %s\n",word);
		return;
	}

	/*octal*/
	result=is_octal(word);
	if(result==-1)
	{
		printf("ERROR: Invalid octal number: %s\n",word);
		return;
	}
	if(result==1)
	{
		printf("Octal constant: %s\n",word);
		return;
	}
	/*invalid decimal*/
	if(is_invalid_decimal(word))
	{
		printf("ERROR: Invalid decimal number: %s\n",word);
		return;
	}

	/*variable should not start with anumber*/
	if(is_invalid_identifier(word))
	{
		printf("ERROR: Variable should not start with a number: %s\n",word);
		return;
	}

	/*Integer*/
	if(is_integer(word))
	{
		printf("Integer constant: %s\n",word);
		return;
	}
	printf("Token: %s\n",word);
}

int main(int argc,char *argv[])
{
	FILE *fp;
	char ch;
	char word[100];
	int i=0;
	int datatype=0;
	int curly_count=0;
	int paren_count=0;
	int square_count=0;
	int square_line=0;
	int square_error=0;
	int line=1;

	if(argc!=2)
	{
		printf("Usage:	./a.out <filename>\n");
		return 0;
	}
	fp=fopen(argv[1],"r");
	if(fp==NULL)
	{
		printf("File is not openend\n");
		return 0;
	}
	while((ch=fgetc(fp))!=EOF)
	{		
		/*White space*/
		if(isspace(ch))
		{
			if(ch=='\n')
			{
				if(square_count==1)
				{
					printf("ERROR: Square brackets should be opened and closed on the same line\n");
					square_error=1;
					square_count=0;

				}
				line++;
			}
			if(i>0)
			{
				word[i]='\0';
				check_token(word,&datatype);
				i=0;
			}
		}
		/*special character*/
		else if(is_special(ch))
		{
			if(i>0)
			{
				word[i]='\0';
				check_token(word,&datatype);
				i=0;
			}
			printf("Token: %c\n",ch);
			if(ch=='{')
			{
				curly_count++;
			}
			else if(ch=='}')
			{
				curly_count--;
				if(curly_count<0)
				{
					printf("ERROR: Closing curly brace without opening brace\n");
					curly_count=0;
				}
			}
			else if(ch=='(')
			{
				paren_count++;
			}
			else if(ch==')')
			{
				paren_count--;
				if(paren_count<0)
				{
					printf("ERROR: Closing paranthesis without opening paranthesis\n");
					paren_count=0;
				}
			}
			else if(ch=='[')
			{
				square_count=1;
				square_line=line;
			}
			else if(ch==']')
			{
				if(square_count==1)
				{
					square_count=0;
				}
				else if(square_error==1)
				{
					square_error=0;
				}
				else
				{				
					printf("ERROR: Closing square bracket without opening bracket\n");
				}
			}		
		}
		/*operator*/
		else if(is_operator(ch))
		{
			if(i>0)
			{
				word[i]='\0';
				check_token(word,&datatype);
				i=0;
			}
			printf("Operator: %c\n",ch);
		}
		/*Normal Character*/
		else
		{
			word[i++]=ch;
		}
	}
	/*LAst token*/
	if(i>0)
	{
		word[i]='\0';
		check_token(word,&datatype);
	}
	if(curly_count>0)
	{
		printf("ERROR: Curly braces are not properly closed\n");
	}
	if(paren_count>0)
	{
		printf("ERROR: Parantheses are not properly closed\n");
	}

	fclose(fp);
	return 0;
}
