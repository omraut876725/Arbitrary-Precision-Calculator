#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
   node *t1=tail1;
   node *t2=tail2;
   node *tem_rs1_head=NULL;
     node *tem_rs1_tail=NULL;
   node *tem_rs2_head=NULL;
     node *tem_rs2_tail=NULL;
   node *fl_head=NULL;
   node *fl_tail=NULL;
    int carry = 0;
    int flag=0;
    int add_zero=0;
  while(t2 != NULL)//while there are still digits left in operand2
  {
    carry = 0;
    t1 = tail1;
    while(t1!= NULL)//while there are still digits left in operand1
    { 
        int prod = (t1->data * t2->data) + carry;//multiply the digits and add the carry from the previous multiplication
        if(prod>9)//if the product is greater than 9 then there is a carry
        {
            carry = prod / 10;
            prod = prod % 10;
        }
        else
        {
            carry = 0;
        }

       
        if(flag==0)//if the first operand is being multiplied then store the result in tem_rs1_head and tem_rs1_tail
        {
        if(insert_first(&tem_rs1_head,&tem_rs1_tail,prod)==  SUCCESS)
         {  
            
            
         }
         else
         {
           printf("Error: to insert first ");
           return ;
         }
        }
        else
        {
            if(insert_first(&tem_rs2_head,&tem_rs2_tail,prod)==  SUCCESS)
         {  
            
            
         }
         else
         {
           printf("Error: to insert first ");
           return ;
         }
        }
         
        t1=t1->prev;
       
    }
       //if carry is not a zero then add to list
       if(carry != 0)
      {
        if(flag == 0)
           insert_first(&tem_rs1_head, &tem_rs1_tail, carry);
        else
         insert_first(&tem_rs2_head, &tem_rs2_tail, carry);
      }
    // Add zeros at the end
        for(int i = 0; i < add_zero; i++)
        {
            if(flag == 0)
                insert_last(&tem_rs1_head, &tem_rs1_tail, 0);
            else
                insert_last(&tem_rs2_head, &tem_rs2_tail, 0);
        }
        add_zero++;
      t2=t2->prev;
      t1=tail1;
    
    if(tem_rs1_head!=NULL&&tem_rs2_head!=NULL)//if both the temporary result lists are not empty then add them and store the result in the final result list
    {

    addition(tem_rs1_tail,tem_rs2_tail,&fl_head, &fl_tail);
    delete_list(&tem_rs1_head,&tem_rs1_tail);
     delete_list(&tem_rs2_head,&tem_rs2_tail);
    
     tem_rs1_head=fl_head;
     tem_rs1_tail=fl_tail;
      fl_head=fl_tail=NULL;
    }
    flag = 1;
  }
 *headR = tem_rs1_head;
*tailR = tem_rs1_tail;
  return ;
}
