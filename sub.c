#include "apc.h"
// substarction of two operands
void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1, *temp2 = tail2;
    int borrow_flag = 0;
    int digit1, digit2, diff;
    
    while(temp1!=NULL||temp2!=NULL)//while there are still digits left in either operand1 or operand2
    {
       
          if(temp1!=NULL)//if there are still digits left in operand1 then get the digit from operand1 else set digit1 to 0
               { digit1 = temp1->data;
                temp1 = temp1->prev;
                }
            else
            {
                digit1=0;   
            }    
      
        if(temp2!=NULL)//if there are still digits left in operand2 then get the digit from operand2 else set digit2 to 0
        {
             digit2 = temp2->data;
                temp2 = temp2->prev;
        }else
        {
            digit2=0;   
        }
         if(borrow_flag==1)
        {
          digit1-=1;
           borrow_flag=0;
        }
           if(digit1<digit2)
           {
               digit1+=10;
               borrow_flag=1;
           }
        diff = digit1 - digit2;
        if(insert_first(headR, tailR, diff)==FAILURE)
        {
            printf("Error occurred while creating result list\n");
            return;
        }
        
    }
    remove_pre_zeros(headR);//remove pre zeros from the result list
}