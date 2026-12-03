/*
===============================================================================
Project Name : Arbitrary Precision Calculator
Name         : Om Raut
Date         : 01 December 2026
Batch ID     : 26019f_009
Language     : C

Description:
    This project implements an Arbitrary Precision Calculator (APC)
 * to perform arithmetic operations on very large numbers that exceed
 * the storage limits of standard C data types such as int, long,
 * and long long.
 *
 * It uses a Doubly Linked List (DLL) to store and process individual
 * digits of large numbers. It supports addition, subtraction,
 * multiplication, and division, including positive and negative
 * operands.
 *
 * The operands and operators are provided through command-line
 * arguments, and the calculated result is displayed on the console.
	
===============================================================================
*/
 
#include "apc.h"
//variable to store the sign of operands
 int sign_op1=0;
 int sign_op2=0;
int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
	//if op1 is positive then sign is 0 else 1
   
    // Validation
	if(cla_validation(argc,argv)==FAILURE)
	{
		printf("Invalid command line arguments\n");
		printf("Usage: ./a.out <operand1> <operator> <operand2>\n");
		return FAILURE;
	}

    // Create 2 lists of operands
	char *opr = argv[1];
	create_list(opr,&head1, &tail1);
    
	opr = argv[3];
	create_list(opr,&head2, &tail2);

    // Remove pre zeros
	remove_pre_zeros(&head1);
	remove_pre_zeros(&head2);
   
    char oper = argv[2][0];

    switch(oper)
    {
	case '+':
	   { 
		if(sign_op1==1 && sign_op2==1)//if both operands are negative then result is negative and addition is performed
		{
			addition(tail1, tail2, &headR, &tailR);
			printf("Result: -");
			print_list(headR);
		}
		else if(sign_op1==0 && sign_op2==0)//if both operands are positive then result is positive and addition is performed
		{
			addition(tail1, tail2, &headR, &tailR);
			printf("Result: ");
			print_list(headR);
	   }
	   else if(sign_op1==1 && sign_op2==0)//if operand1 is negative and operand2 is positive then subtraction is performed and result is determined based on the comparison of operands
	   {
		   int ret=compare_list(head1, head2);//compare the two operands
		   if(ret==OPERAND1)
		   {
			   subtraction(tail1, tail2, &headR, &tailR);
			   printf("Result: -");
			   print_list(headR);
		   }
		   else if(ret==OPERAND2)
		   {
			   subtraction(tail2, tail1, &headR, &tailR);
			   printf("Result: ");
			   print_list(headR);
		   }
		   else
		   {
			   printf("Result: 0\n");
		   }
	   }
	   else if(sign_op1==0 && sign_op2==1)//if operand1 is positive and operand2 is negative then subtraction is performed and result is determined based on the comparison of operands
	   {
		   int ret=compare_list(head1, head2);
		   if(ret==OPERAND1)
		   {
			   subtraction(tail1, tail2, &headR, &tailR);
			   printf("Result: ");
			   print_list(headR);
		   }
		   else if(ret==OPERAND2)
		   {
			   subtraction(tail2, tail1, &headR, &tailR);
			   printf("Result: -");
			   print_list(headR);
		   }
		   else
		   {
			   printf("Result: 0\n");
		   }
	   }
	   break;

	case '-':
	        {
				if(sign_op1==1 && sign_op2==1)//if both operands are negative then subtraction is performed and result is determined based on the comparison of operands
				{
					int ret=compare_list(head1, head2);
					if(ret==OPERAND1)
					{
						subtraction(tail1, tail2, &headR, &tailR);
						printf("Result: -");
						print_list(headR);
					}
					else if(ret==OPERAND2)
					{
						subtraction(tail2, tail1, &headR, &tailR);
						printf("Result: ");
						print_list(headR);
					}
					else
					{
						printf("Result: 0\n");
					}
				}
				else if(sign_op1==0 && sign_op2==0)//if both operands are positive then subtraction is performed and result is determined based on the comparison of operands
				{
					int ret=compare_list(head1, head2);
					if(ret==OPERAND1)
					{
						subtraction(tail1, tail2, &headR, &tailR);
						printf("Result: ");
						print_list(headR);
					}
					else if(ret==OPERAND2)
					{
						subtraction(tail2, tail1, &headR, &tailR);
						printf("Result: -");
						print_list(headR);
					}
					else
					{
						printf("Result: 0\n");
					}
				}
				else if(sign_op1==1 && sign_op2==0)//if operand1 is negative and operand2 is positive then addition is performed and result is negative
				{
					addition(tail1, tail2, &headR, &tailR);
					printf("Result: -");
					print_list(headR);
				}
				else if(sign_op1==0 && sign_op2==1)//if operand1 is positive and operand2 is negative then addition is performed and result is positive
				{
					addition(tail1, tail2, &headR, &tailR);
					printf("Result: ");
					print_list(headR);
				}
			break;
			 }

	
	case 'X':
			{
				if(sign_op1==1 && sign_op2==1)//if both operands are negative then multiplication is performed and result is positive
				{
					multiplication(tail1,tail2,&headR,&tailR);
					 remove_pre_zeros(&headR);
					printf("Result: ");
					print_list(headR);
				}
				else if(sign_op1==0 && sign_op2==0)//if both operands are positive then multiplication is performed and result is positive
				{
					multiplication(tail1,tail2,&headR,&tailR);
					remove_pre_zeros(&headR);
					printf("Result: ");
					print_list(headR);
				}
				else
				{
					multiplication(tail1,tail2,&headR,&tailR);
					remove_pre_zeros(&headR);
					printf("Result: -");
					print_list(headR);
				}
			break;
			}

	case '/':
	          remove_pre_zeros(&headR);
			  if(sign_op1==1 && sign_op2==1)//if both operands are negative then division is performed and result is positive
			  {
				 if(head2->data==0)//if operand2 is zero then division cannot be performed
				  {
					  printf("Error: Division cannot be performed\n");
					  return 0;
				  }
				  division(head1,head2,tail2,&headR,&tailR);
				  printf("Result: ");
				  print_list(headR);
			  }
			  else if(sign_op1==0 && sign_op2==0)//if both operands are positive then division is performed and result is positive
			  {
				  if(head2->data==0)//if operand2 is zero then division cannot be performed
				  {
					  printf("Error: Division cannot be performed\n");
					  return 0;
				  }
				 
				  division(head1,head2,tail2,&headR,&tailR);
				  printf("Result: ");
				  print_list(headR);
			  }
			  else
			  {
				  if(head2->data==0)//if operand2 is zero then division cannot be performed
				  {
					  printf("Error: Division cannot be performed\n");
					  return 0;
				  }
				  division(head1,head2,tail2,&headR,&tailR);
				  printf("Result: -");
				  print_list(headR);
			  }
	    break;

	default:
	    printf("Invalid operator\n");
    }
}
}
