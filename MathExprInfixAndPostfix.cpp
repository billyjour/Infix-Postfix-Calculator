#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <conio.h>
#include <ctype.h>
	
struct TMathExpr{
	char Oprt, Variable[33];
	double value;
	TMathExpr *Next;
} *HInfix, *TInfix, *HPostfix, *TPostfix, *Top, *STop, *New, *Help, *Del;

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
	
bool isValidDouble(char *s){
    int i = 0, len = strlen(s), dotCount = 0;
    if (len == 0) return false;
    if (s[0] == '-') i = 1;     // skip minus
    if (i == len) return false; // hanya "-" saja
    for (; i < len; i++){
        if (s[i] == '.'){
            dotCount++;
            if (dotCount > 1)  return false;
            if (i == 0)        return false;
            if (i == len - 1)  return false;
        } else if (!isNumeric(s[i])){
            return false;
        }
    }
    return true;
}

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
//	if (o == 'v') printf("  >> InsertInfix angka: %.3f\n", v);
//    else if (o == 'V') printf("  >> InsertInfix var: %s\n", V);
//    else printf("  >> InsertInfix oprt: %c\n", o);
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
	
void SPush(char o, char V[], double v){
	New = (struct TMathExpr*) malloc (sizeof (struct TMathExpr));
	New->Oprt = o;
	strcpy(New->Variable, V);
	New->value = v;
	New->Next = STop;
	STop = New;
}
	
void SPop(char &o, char V[], double &v){
	o = STop->Oprt;
	strcpy(V, STop->Variable);
	v = STop->value;
	Del = STop;
	STop = STop->Next;
		free(Del);
}
		 
	
int main(){
		
	char expr[256] = "", c, sOprnd[32], ErrMsg[256] = "", sTmp[33], opt ='y';
	int i, j, p, l, open, close;
	double Oprnd1, Oprnd2, result, res, first;
	bool error, valid, repeat, implicitMul, hadOperand;
	
	do{
		system("cls");
		
			
		
		HInfix = TInfix = HPostfix = TPostfix = Top = NULL;
		ErrMsg[0] = expr[0] = 0;
		error = implicitMul = hadOperand = false, valid = repeat = first = true;
		open = close = 0; // brackets
		
		printf("Data Structure - Infix to postfix expression converter and evaluator using stack and queue.\n");
		for(i = 0; i < 100; i++)printf("-");
		printf("\nExample:\n => 5+10\n");
		printf(" => 4*(12-5)\n");
		printf(" => -1-2-3\n");
		printf(" => 1.23+(-12)\n");
		printf(" => 5x+y\n");
		printf(" => 20-(-2)\n");
		printf(" => 12*32/12\n");
		printf(" => (2010c + 105b)^d + (d^c-c^d)/10c - 10b\n");	
		for(i = 0; i < 100; i++)printf("-");
		printf("\nEnter a mathematical expression: "); scanf("%[^\n]", expr);		fflush(stdin);
			
			
		if (strlen(expr) == 0){
			
			printf("Error: expression cannot be empty!\n");
			printf("Press any key to return to the main menu.\n");
			getch();
			continue;
		}
			
		
		j = 0;
		p = strlen(expr);
		for (i = 0; i < p; i++){
			c = expr[i];

			if (c == '-'){
				bool unary = (!HInfix && j == 0);
				if (!unary && j == 0 && TInfix) unary = (isOprt(TInfix->Oprt) || TInfix->Oprt == '(')	;
				if (unary) {
					if (j > 0){
						sOprnd[j] = 0;
						j = 0;
						isUpperCase(sOprnd[0]) || isLowerCase(sOprnd[0]) ? InsertInfix('V', sOprnd, 0) : InsertInfix('v', "", atof(sOprnd));
					}
					sOprnd[j++] = c; 
					continue;	
				}
			}
				
			if (isUpperCase(c) || isLowerCase(c) || isNumeric(c) || c == '.'){
								
				if (j > 0){
					if ((isUpperCase(sOprnd[0]) || isLowerCase(sOprnd[0])) != (isUpperCase(c) || isLowerCase(c))){
						if (j == 1 && sOprnd[0] == '-' && (isUpperCase(c) || isLowerCase(c))){
							j = 0;
							InsertInfix('v', "", 0);
							InsertInfix('-', "", 0);
						} else {
							sOprnd[j] = 0;
							j = 0;
							if (isUpperCase(sOprnd[0]) || isLowerCase(sOprnd[0])){
					            InsertInfix('V', sOprnd, 0);
       					 	} else {
					            if (!isValidDouble(sOprnd)){
									strcat(ErrMsg, "Error: invalid number '");
									strcat(ErrMsg, sOprnd);
									strcat(ErrMsg, "'\n");
									break;
								}
        						InsertInfix('v', "", atof(sOprnd));
   						    }
       					 	InsertInfix('*', "", 0);
        					implicitMul = true;
        					hadOperand = true;
						}
					}
				}
				sOprnd[j++] = c;
				hadOperand = true;
			} else if ( isOprt(c) || c == '(' || c == ')'){
				if (c == '(') open++;
				else if (c == ')') close++;			
					
				if (isOprt(c) && TInfix && isOprt(TInfix->Oprt) && !implicitMul && !hadOperand){
					strcat(ErrMsg, "Error: double operator '");
					l = strlen(ErrMsg);
					ErrMsg[l] = TInfix->Oprt;
					ErrMsg[l+1] = 0;
					strcat(ErrMsg, "' and '");
					l = strlen(ErrMsg);
					ErrMsg[l] = c;
					ErrMsg[l+1] = 0;
					strcat(ErrMsg, "'\n");
					break;
				}
				implicitMul = false;
				hadOperand = false;
						
				if (j > 0){
				    sOprnd[j] = 0; j = 0;
				    if (isUpperCase(sOprnd[0]) || isLowerCase(sOprnd[0])){
				        InsertInfix('V', sOprnd, 0);
				    } else if (strcmp(sOprnd, "-") == 0){
				        // unary minus sebelum '(' seperti -(-3)
				        InsertInfix('v', "", 0);
				        InsertInfix('-', "", 0);
				    } else {
				        if (!isValidDouble(sOprnd)){
				            strcat(ErrMsg, "Error: invalid number '");
				            strcat(ErrMsg, sOprnd);
				            strcat(ErrMsg, "'\n");
				            break;
				        }
				        InsertInfix('v', "", atof(sOprnd));  // ? ini yang hilang di kode kamu
				    }
				    hadOperand = true;
				}
	
				InsertInfix(c, "", 0);
				implicitMul = false;
				hadOperand = false;
				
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
    		sOprnd[j] = 0; j = 0;
    		if (isUpperCase(sOprnd[0]) || isLowerCase(sOprnd[0])){
        		InsertInfix('V', sOprnd, 0);
		    } else {
        		if (!isValidDouble(sOprnd)){
				strcat(ErrMsg, "Error: invalid number '");
				strcat(ErrMsg, sOprnd);
				strcat(ErrMsg, "'\n"); }  
        	else InsertInfix('v', "", atof(sOprnd));
    		}
		}
				
		if (ErrMsg[0] != 0){
			puts(ErrMsg);
			ErrMsg[0] = 0;
			valid = false;
		} else if (open != close){
			strcat(ErrMsg, "Error: There are more brackets ");
			open > close ? printf("%s'(' than brackets ')', less than %d brackets ')'\n", ErrMsg, open-close) : 
			printf("%s ')' than brackets '(', less than %d brackets ')'\n", ErrMsg, close-open);
			valid = false;
		} else if (HInfix && isOprt(HInfix->Oprt)){
 		    printf("Error: expression cannot start with operator '%c'\n", HInfix->Oprt);
 		    valid = false;
		} else if (TInfix && isOprt(TInfix->Oprt)){
    		printf("Error: expression cannot end with operator '%c'\n", TInfix->Oprt);
	   		valid = false;
		}
		
		if (!valid){
			FreeList(HInfix);
			HInfix = TInfix = NULL;
			printf("Press any key to return to the main menu.\n");
			getch();
			continue;
		}
	
		printf("Infix\t: ");
		PrintNotation(HInfix);
			
		// 7 rules of conversion from infix notation to postfix notation
		for (Help = HInfix; Help; Help = Help->Next){
			if (Help->Oprt == 'v' || Help->Oprt == 'V')			InsertPostfix(Help->Oprt, Help->Variable, Help->value);
			else if (!Top)										Push(Help->Oprt, Help->Variable, Help->value);
			else if (Help->Oprt == '(')							Push(Help->Oprt, Help->Variable, Help->value);			
			else if (Help->Oprt == ')'){
				while (Top && Top->Oprt != '('){
					Pop(c, sOprnd, result);
					InsertPostfix(c, sOprnd, result);
				}
				if (Top) Pop(c, sOprnd, result);
			}
			else if (Top->Oprt == '(')							Push(Help->Oprt, Help->Variable, Help->value);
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
		puts("");
		
		for (Help = HPostfix; Help; Help = Help->Next){
			if (Help->Oprt == 'v') SPush('v', "", Help->value);
			else if (Help->Oprt == 'V'){
				double val = 0;
				bool found = false;
				for (TMathExpr *t = HPostfix; t != Help; t = t->Next){
					if (t->Oprt == 'V' && strcmp(t->Variable, Help->Variable) == 0){
						val = t->value;
						found = true;
						break;
					} 
				}
				if (!found){
					char inputStr[64];
					bool valid = false;
						while (!valid){
						printf(" => Input the value of %s = ", Help->Variable); scanf("%s", inputStr);		fflush(stdin);
						if (isValidDouble(inputStr)){
							valid = true;
							val = atof(inputStr);
							Help->value = val;
						} else printf("INVALID INPUT! Please enter a valid number (example: 3 or 3.14)\n");
					}
				}
				SPush('v', "", val);
			} else {
				SPop(c, sOprnd, Oprnd2);
				SPop(c, sOprnd, Oprnd1);
				switch(Help->Oprt){
					case '+': res = Oprnd1 + Oprnd2; break;
					case '-': res = Oprnd1 - Oprnd2; break;
					case '*': res = Oprnd1 * Oprnd2; break;
					case '^': res = pow(Oprnd1, Oprnd2); break;
					case '/':
						if (Oprnd2 == 0){
							printf("Error: division by zero!\n");
							error = true;
						} else {
							res = Oprnd1 / Oprnd2;
						}
						break;
					default: res = 0; break;
				}
				if (error) break;
				SPush('v', "", res);
			}
		}
		
		if (!error){
			SPop(c, sOprnd, res);
			printf("Result\t: %.6f\n", res);
		}
		
		FreeList(HInfix);
		FreeList(HPostfix);
		FreeList(Top);
		FreeList(STop);
		
		do{
	 		printf("\nAgain? [y/n]: "); opt = getch();
		} while (tolower(opt) != 'y' && tolower(opt) != 'n');
	
	} while (tolower(opt) == 'y');
		 	
	return 0;
}
