#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct TMathExpr{
	char Oprt, Variable[33];
	double value;
	TMathExpr *Next;
} *HInfix, *TInfix, *HPostfix, *TPostfix, *Top, *New, *Help, *Del;

void FreeList(TMathExpr *Head) {
    TMathExpr *curr = Head;
    TMathExpr *next;
    while (curr != NULL) {
        next = curr->Next;
        free(curr);
        curr = next;
    }
}

bool isUpperCase(char c)	{return c>='A' && c<='Z';}
bool isLowerCase(char c) 	{return c>='a' && c<='z';}
bool isNumeric(char c) 		{return c>='0' && c<='9';}

bool isOprt(char o){
	switch (o){
	case '+': case '-': case '*': case '/': case '^': return true;
	default : return false;				
	}
}

unsigned char Priority(char o){
	switch (o){
		case '^':			return 3;
		case '*': case '/':	return 2;
		case '+': case '-':	return 1;
		default :			return 0;		
	}
}

void PrintNotation(TMathExpr *Head){
	TMathExpr *ShowExpr;
	for (ShowExpr = Head; ShowExpr; ShowExpr = ShowExpr->Next){
		switch (ShowExpr->Oprt){
			case 'V': printf("%s ", ShowExpr->Variable); 	break;
			case 'v': printf("%0.3f ", ShowExpr->value); 	break;
			default : printf("%c ", ShowExpr->Oprt);		break;
		}
	}
	puts("");
}
/* 

o 		: Tipe token -- 'v'=angka, 'V'=variabel, atau operator (+, -, *, /)
V[] 	: Nama variabel (diisi "" kalau bukan variabel)
v		: Nilai angka (diisi 0 kalau bukan angka)

*/

void InsertInfix(char o, char V[], double v){
	New = (struct TMathExpr*) malloc (sizeof (struct TMathExpr));
	New->Oprt = o;
	strcpy(New->Variable, V);
	New->value = v;
	New->Next = NULL;
	if (HInfix){
		TInfix->Next = New;
		TInfix = New;
	} else HInfix = TInfix = New;
}

void InsertPostfix(char o, char V[], double v){
	New = (struct TMathExpr*) malloc (sizeof (struct TMathExpr));
	New->Oprt = o;
	strcpy(New->Variable, V);
	New->value = v;
	New->Next = NULL;
	if (HPostfix){
		TPostfix->Next = New;
		TPostfix = New;
	} else HPostfix = TPostfix = New;
}

void Push(char o, char V[], double v){
	New = (struct TMathExpr*) malloc (sizeof (struct TMathExpr));
	New->Oprt = o;
	strcpy(New->Variable, V);
	New->value = v;
	New->Next = Top;
	Top = New;
}

void Pop(char &o, char V[], double &v){
	o = Top->Oprt;
	strcpy(V, Top->Variable);
	v = Top->value;
	Del = Top;
	Top = Top->Next;
	free(Del);
}

int main(){
	
	char expr[256] = "12.2 + ( (X - 2) * 2 ) ^ 2 * 3 / 2", c, sOprnd[32];
	char ErrMsg[256] = "", sTmp[33];
	int i, j, p, l;
	double Oprnd1, Oprnd2, result;
	bool repeat;
	
	HInfix = TInfix = HPostfix = TPostfix = Top = NULL;
	
	j = 0;
	p = strlen(expr);
	for (i = 0; i < p; i++){
		c = expr[i];
		if (isUpperCase(c) || isLowerCase(c) || isNumeric(c) || c == '.'){
			sOprnd[j++] = c;
		} else if ( isOprt(c) || c == '(' || c == ')'){
			if (j > 0){
				sOprnd[j] = 0;
				j = 0;
				if (isUpperCase(sOprnd[0]) || isLowerCase(sOprnd[0])) InsertInfix('V', sOprnd, 0);
				else InsertInfix('v', "", atof(sOprnd));
			}
			InsertInfix(c, "", 0);
		} else if (c != ' '){
			strcat(ErrMsg, "Illegal character: ");
			l = strlen(ErrMsg);
			ErrMsg[l] = c;
			ErrMsg[l+1] = 0;
			strcat(ErrMsg, " at char ");
			itoa(i, sTmp, 10);
			strcat(ErrMsg, sTmp);
			strcat(ErrMsg, "\n");
		}
	}
		
		if (j > 0){
			sOprnd[j] = 0;
			j = 0;
			if (isUpperCase(sOprnd[0]) || isLowerCase(sOprnd[0])) InsertInfix('V', sOprnd, 0);
			else InsertInfix('v', "", atof(sOprnd));
		}
		
		if (ErrMsg[0] == 0){
			printf("Infix\t: ");
			PrintNotation(HInfix);
		} else puts(ErrMsg);
		
		
		// 7 rules of conversion from infix notation to postfix notation
		for (Help = HInfix; Help; Help = Help->Next){
			if (Help->Oprt == 'v' || Help->Oprt == 'V')			InsertPostfix(Help->Oprt, Help->Variable, Help->value);
			else if (!Top)										Push(Help->Oprt, Help->Variable, Help->value);
			else if (Help->Oprt == '(')							Push(Help->Oprt, Help->Variable, Help->value);
			else if (Top->Oprt == '(')							Push(Help->Oprt, Help->Variable, Help->value);
			else if (Help->Oprt == ')'){
				while (Top->Oprt != '('){
					Pop(c, sOprnd, result);
					InsertPostfix(c, sOprnd, result);
				}
				Pop(c, sOprnd, result);
			}
			else if (Priority(Help->Oprt) > Priority(Top->Oprt)) Push(Help->Oprt, Help->Variable, Help->value);
			else {
				if (!Top) repeat = false;
				else repeat = Priority(Help->Oprt) <= Priority(Top->Oprt);
				while (repeat){
					Pop(c, sOprnd, result);
					InsertPostfix(c, sOprnd, result);
					if (!Top) repeat = false;
					else repeat = Priority(Help->Oprt) <= Priority(Top->Oprt);
				}
				Push(Help->Oprt, Help->Variable, Help->value);
			}
		}
	
	while (Top){
		Pop(c, sOprnd, result);
		InsertPostfix(c, sOprnd, result);
	}

	printf("Postfix\t: ");
	PrintNotation(HPostfix);
	
	FreeList(HInfix);
	FreeList(HPostfix);
	FreeList(Top);
	 	
	return 0;
}
