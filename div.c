#include "apc.h"

void division(node *head_l1, node *head_op2,node *tail_op2, node **headR, node **tailR)
{
  node *head_op1=NULL;
  node *tail_op1=NULL;
  node *temp_l1=head_l1;
  node *head_SR=NULL;
  node *tail_SR=NULL;
  int sub_count=0;
  if (temp_l1 == NULL)
    return;

insert_last(&head_op1, &tail_op1, temp_l1->data);

while (temp_l1 != NULL &&
       compare_list(head_op1, head_op2) == OPERAND2)
{
    temp_l1 = temp_l1->next;

    if (temp_l1 != NULL)
        insert_last(&head_op1, &tail_op1, temp_l1->data);
}

if (temp_l1 == NULL &&
    compare_list(head_op1, head_op2) == OPERAND2)
{
    insert_last(headR, tailR, 0);
    return;
}

  while(temp_l1!=NULL)//while there are still digits left in operand1
  { sub_count=0;
  while(compare_list(head_op1,head_op2)==OPERAND1
         ||compare_list(head_op1,head_op2)==SAME)
  {
    
  subtraction(tail_op1,tail_op2,&head_SR,&tail_SR);//subtract operand2 from operand1 and store the result in a new list
  sub_count++;
  delete_list(&head_op1,&tail_op1);
  head_op1=head_SR;
  tail_op1=tail_SR;
  head_SR=NULL;
  tail_SR=NULL;
  
  }
  insert_last(headR,tailR,sub_count);
 
 
  temp_l1=temp_l1->next;
   if(temp_l1)
  insert_last(&head_op1,&tail_op1,temp_l1->data);
   remove_pre_zeros(&head_op1);
}
}
