#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
 node *temp1 = tail1, *temp2 = tail2;
 int carry = 0;
 int digit1, digit2, sum;
    while(temp1!=NULL || temp2!=NULL)
    {
        if(temp1!=NULL)
        {
             digit1 = temp1->data;
                temp1 = temp1->prev;
        }
        else
        {
            digit1=0;
        }
        if(temp2!=NULL)
        {
             digit2 = temp2->data;
                temp2 = temp2->prev;
        }
        else
        {
            digit2=0;
        }
        sum = digit1 + digit2 + carry;
        carry = sum/10;
        int res=sum%10;
        if(insert_first(headR, tailR, res)==FAILURE)
        {
            printf("Error occurred while creating result list\n");
            return;
        }
    }
    if(carry)
    {
        if(insert_first(headR, tailR, carry)==FAILURE)
        {
            printf("Error occurred while creating result list\n");
            return;
        }
    }
}
