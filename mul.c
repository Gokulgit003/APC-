#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1=tail1;  //Pointer to traverse first operand (from LSB)
    node *temp2=tail2;  //Pointer to traverse second operand (from LSB)
    //Temporary result for each partial product
    node *headR1=NULL;  
    node *tailR1=NULL;  
    //Temporary list for addition result
    node *headAR=NULL;
    node *tailAR=NULL;
    int carry=0,count=0,res;
    //Traverse second operand digit by digit
    while(temp2!=NULL)
    {
        // Add required trailing zeros based on the count
        for(int i=0;i<count;i++)
        {
            insert_first(&headR1,&tailR1,0);
        }
        //Multiply current digit of operand2 with entire operand1
        while(temp1!=NULL)
        {
            res=temp1->data * temp2->data + carry;
            int data=res%10;  //Extract digit
            carry=res/10;     //update carry
            if(count==0)
            {
                // First multiplication directly stored in final result
                insert_first(headR,tailR,data);
            }
            else
            {
                // Store partial product in temporary list
                insert_first(&headR1,&tailR1,data);
            }
            //move the temp1 to the previous node
            temp1=temp1->prev;
        }
        //increment the count
        count++;
         // Add partial product to final result
        if(count>0)
        {
            addition(*tailR,tailR1,&headAR,&tailAR);
             // Delete old result and temporary lists
            delete_list(headR,tailR);
            delete_list(&headR1,&tailR1);
            // Update final result pointers
            *headR=headAR;
            *tailR=tailAR;
            // Reset addition list
            headAR=tailAR=NULL;
        }
        temp2=temp2->prev; //move the temp2 to the previous node
        temp1=tail1;  //reset operand1 pointer
    }
    //store the carry if carry is 1
    if(carry)
    {   
        insert_first(headR,tailR,1);
    }
}
