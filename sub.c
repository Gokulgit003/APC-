#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow_flag=0,digit1,digit2,res;
    node *temp1=tail1;       // Traverse first operand from LSB
    node *temp2=tail2;       // Traverse first operand from LSB
    // Continue until all digits of operand1 are processed
    while(temp1!=NULL)
    {
        digit1=temp1->data;    // Get current digit of operand1
        // Get digit of operand2 if available
        if(temp2!=NULL)
        {
            digit2=temp2->data;
            temp2=temp2->prev;   //move the temp2 to the previous node
        }
        else
        {
            digit2=0;      // If operand2 ends, treat digit as 0
        }
        // Apply previous borrow if exists
        if(borrow_flag)
        {
            digit1=digit1-1;
            borrow_flag=0;
        }
        // If digit1 is smaller, borrow from next higher digit
        if(digit1 < digit2)
        {
            digit1=digit1+10;
            borrow_flag=1;
        }
        res=digit1-digit2;         // Calculate subtraction result for current digit
        insert_first(headR,tailR,res);    // Insert result digit at beginning
        temp1=temp1->prev;    //move the temp1 to the previous node
    }
    //remove the zeros occurring from the beginning
    remove_pre_zeros(headR,tailR);
}
