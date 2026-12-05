#include "apc.h"
#include<ctype.h>
#include<stdlib.h>
// Function definitions
extern int sign_op1;
extern int sign_op2;
int cla_validation(int argc, char *argv[])
{
    if(argc!=4)
        return FAILURE;
        //check sign of operands
        if(argv[1][0]=='-')
        {
          sign_op1=1;
        }
        else
        {
            sign_op1=0;
        }
         if(argv[3][0]=='-')
        {
          sign_op2=1;
        }
        else
        {
            sign_op2=0;
        }
   for(int i=0;i<strlen(argv[1]);i++)
   {
    if(i==0&&argv[1][i]=='-')//if operand1 is negative then continue checking for digits from index 1
    {
        continue;
    }
    else if(i==0&&argv[1][i]=='+')
    {
        continue;
    }
      if(!isdigit(argv[1][i]))
        return FAILURE;
   }
   for(int i=0;i<strlen(argv[3]);i++)
    {
        if(i==0&&argv[3][i]=='-')//if operand2 is negative then continue checking for digits from index 1
    {
        continue;
    }
    else if(i==0&&argv[3][i]=='+')//if operand2 is positive then continue checking for digits from index 1
    {
        continue;
    }
      if(!isdigit(argv[3][i]))    
      return FAILURE;
    }
        return SUCCESS;
}
void create_list(char *opr, node **head, node **tail)
{  
     int start=0;
     if(opr[0]=='-'||opr[0]=='+')
     {
        start=1;
     }
    for(int i=start;i<strlen(opr);i++)
    {
       
        
       int data=opr[i]-'0';

        if(insert_last(head, tail, data)==FAILURE)
        {
            printf("Error occurred while creating list\n");
            return;
        }
      
    }
}
int insert_last(node **head, node **tail, int data)
{
    node *new_node = malloc(sizeof(node));
    if(new_node==NULL)
        return FAILURE;
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;
    if(*head==NULL)
    {
        new_node->prev = NULL;
        *head = new_node;
        *tail = new_node;
        return SUCCESS;
    }
    new_node->prev = *tail;
    (*tail)->next = new_node;
    *tail = new_node;
    return SUCCESS;
}
// Function to perform addition of two linked lists
int insert_first(node **head, node **tail, int data)
{
    node *new_node = malloc(sizeof(node));
    if(new_node==NULL)//check if memory allocation was successful
        return FAILURE;
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;
    if(*head==NULL)//if the list is empty then the new node becomes both head and tail
    {
       
        *head = new_node;
        *tail = new_node;
        return SUCCESS;
    }
    new_node->next = *head;
    (*head)->prev = new_node;
    *head = new_node;
    return SUCCESS;
}
// Function to print the linked list
void print_list(node *head)
{
    node *temp = head;
    while(temp!=NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
    printf("\n");
}
//remove pre zeros
void remove_pre_zeros(node **head)
{ 
    node *temp = *head;
    while(temp!=NULL && temp->data==0)//if the data of the current node is zero then remove it from the list
    {
         if((*head)->next==NULL)
       {
          
           break;
       }
       
       *head = temp->next;
        free(temp);
       (*head)->prev = NULL;
      temp=*head;
    }
}
//list length
int list_len(node *head)
{
    int len=0;
    node *temp=head;
    while(temp!=NULL)
    {
        len++;
        temp=temp->next;
    }
    return len;
}
//compare two lists
int compare_list(node *head1, node *head2)
{
    int len1=list_len(head1);
    int len2=list_len(head2);
    if(len1>len2)
        return OPERAND1;
    else if(len2>len1)
        return OPERAND2;
    else
    {
        node *temp1=head1;
        node *temp2=head2;
        while(temp1!=NULL && temp2!=NULL)
        {
            if(temp1->data>temp2->data)
                return OPERAND1;
            else if(temp2->data>temp1->data)
                return OPERAND2;
            temp1=temp1->next;
            temp2=temp2->next;
        }
        return SAME;
    }
}
// Function to delete the entire linked list and free memory
int delete_list(node **head, node **tail)
{
    if(*head==NULL)
    {
        return FAILURE;
    }
    node *tem1=*head;
    node *tem2=NULL;
    while(tem1!=NULL)
    {
        tem2=tem1->next;
        free(tem1);
        tem1=tem2;
    }
    *head=NULL;
    *tail=NULL;
    return SUCCESS;
}