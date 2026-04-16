#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1=tail1;     // Traverse first operand from LSB
    node *temp2=tail2;     // Traverse second operand from LSB
    int digit1,digit2,res,sum=0,carry=0;
    // Continue until both operands are fully processed
    while(temp1!=NULL || temp2!=NULL)
    {
        // Get digit from operand1 if available
        if(temp1!=NULL)
        {
            digit1=temp1->data;
            temp1=temp1->prev;    //move the temp1 to the previous node
        }
        else
        {
            digit1=0;         // If operand1 ends, treat as 0
        }
        // Get digit from operand2 if available
        if(temp2!=NULL)
        {
            digit2=temp2->data;
            temp2=temp2->prev;      //move the temp2 to the previous node
        }
        else
        {
            digit2=0;         // If operand2 ends, treat as 0
        }
        // Calculate sum of digits including carry
        sum=digit1+digit2+carry;    
        res=sum%10;        // Extract result digit
        carry=sum/10;      // Update carry
        insert_first(headR,tailR,res);    // insert result at the beginning
    }
    // If carry remains after final addition
    if(carry)
    {
        insert_first(headR,tailR,1);
    }
}
