#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;

    // Validation for command line arguments
	if(cla_validation(argc,argv)==FAILURE)
	{
		return 0;
	}

    // Create 2 lists of operands
	create_list(argv[1],&head1,&tail1);
	create_list(argv[3],&head2,&tail2);

    // Remove pre zeros
	remove_pre_zeros(&head1,&tail1);
	remove_pre_zeros(&head2,&tail2);

	//flag to detect sign of operands and result
	int neg_flag1=0,neg_flag2=0,neg=0;
	//check if operand1 is negative
	if(argv[1][0]=='-')
	{
		neg_flag1=1;
	}
	//check if operand2 is negative
	if(argv[3][0]=='-')
	{
		neg_flag2=1;
	}
	//get operator
    char oper = argv[2][0];
	//perfrom operations based on the operator using switch case
    switch(oper)
    {
		case '+':
			//perform addition operation
			if(neg_flag1 && neg_flag2)
			{
				addition(tail1,tail2,&headR,&tailR);
				neg=1;
			}
			else if(neg_flag1==1 && neg_flag2==0)
			{
				if(compare_list(head1,head2)==OPERAND1)
				{
					//perform subtraction operation
					subtraction(tail1,tail2,&headR,&tailR);
					neg=1;
				}
				else
				{
					//perform subtraction operation
					subtraction(tail2,tail1,&headR,&tailR);
				}
			}
			else if(neg_flag1==0 && neg_flag2==1)
			{
				if(compare_list(head1,head2)==OPERAND1)
				{
					//perform subtraction operation
					subtraction(tail1,tail2,&headR,&tailR);
				}
				else if(compare_list(head1,head2)==OPERAND2)
				{
					//perform subtraction operation
					subtraction(tail2,tail1,&headR,&tailR);
					neg=1;
				}
				else
				{
					//if both the lists are equal result will be 0
					insert_last(&headR,&tailR,0);
				}
			}
			else
			{
				addition(tail1,tail2,&headR,&tailR);
			}
			break;

		case '-':
			//perform subtraction operation
			if(neg_flag1 && neg_flag2)
			{
				if(compare_list(head1,head2)==OPERAND1)
				{
					subtraction(tail1,tail2,&headR,&tailR);
					neg=1;
				}
				else
				{
					subtraction(tail2,tail1,&headR,&tailR);
				}
			}
			else if(neg_flag1==0 && neg_flag2==1)
			{
				//perfrom addition operation
				addition(tail1,tail2,&headR,&tailR);
			}
			else if(neg_flag1==1 && neg_flag2==0)
			{
				//perfrom addition operation
				addition(tail1,tail2,&headR,&tailR);
				neg=1;
			}
			else
			{
				if(compare_list(head1,head2)==OPERAND1)
				{
					subtraction(tail1,tail2,&headR,&tailR);
				}
				else if(compare_list(head1,head2)==OPERAND2)
				{
					subtraction(tail2,tail1,&headR,&tailR);
					neg=1;	
				}
				else
				{
					insert_first(&headR,&tailR,0);
				}
			}
			break;

		case 'x':
		case 'X':
			//perfrom multiplication operation
			neg=neg_flag1^neg_flag2;
			multiplication(tail1,tail2,&headR,&tailR);
			break;

		case '/':
			//perfrom division operation
			if(head1->data == 0)
			{
				printf("Error: Number can't be divided by 0\n");
			}
			else if(compare_list(head1,head2)==OPERAND2)
			{
				insert_first(&headR,&tailR,0);
			}
			else
			{
				neg=neg_flag1^neg_flag2;
				division(head1, head2, tail2, &headR, &tailR);
			}
			break;

		default:
			printf("Invalid operator\n");
		}
		//print final result
		printf("Operand 1: %s\n",argv[1]);
		printf("Operation: %s\n",argv[2]);
		printf("Operand 2: %s\n",argv[3]);
		printf("Result   : ");
		//remove zero occurring from leading
		remove_pre_zeros(&headR,&tailR);
		//if negative operand print '-'
		if(neg)
		{
			printf("-");
		}
		//print the result
		print_list(headR);
		printf("\n");
}

