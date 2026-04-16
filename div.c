#include "apc.h"

void division(node *headL1, node *head_OPR2, node *tail_OPR2, node **headR, node **tailR)
{
    node *head_OPR1=NULL;     // Temporary dividend list
    node *tail_OPR1=NULL;
    node *temp_L1=headL1;     // Pointer to traverse original dividend
    // Store subtraction result
    node *head_SR=NULL;    
    node *tail_SR=NULL;
    int sub_count=0;      //count how many times divisor 
     // Insert first digit of dividend into temporary list
    insert_last(&head_OPR1,&tail_OPR1,temp_L1->data);
    // If temporary dividend is smaller than divisor, bring next digit
    if(compare_list(head_OPR1,head_OPR2)==OPERAND2)
    {
        temp_L1=temp_L1->next;
        insert_last(&head_OPR1,&tail_OPR1,temp_L1->data);
    }
    // Process remaining digits of dividend
    while(temp_L1!=NULL)
    {
        sub_count=0;   // Reset subtraction counter
        while(compare_list(head_OPR1,head_OPR2)==OPERAND1 || compare_list(head_OPR1,head_OPR2)==SAME)
        {
            subtraction(tail_OPR1,tail_OPR2,&head_SR,&tail_SR);
            // Reset subtraction counter
            delete_list(&head_OPR1,&tail_OPR1);
            head_OPR1=head_SR;
            tail_OPR1=tail_SR;
            // Reset subtraction list
            head_SR=tail_SR=NULL;
            sub_count++;    // Increase quotient digit
        } 
        insert_last(headR,tailR,sub_count);
        // Bring next digit from original dividend
        temp_L1=temp_L1->next;
        if(temp_L1!=NULL)
        {
            insert_last(&head_OPR1,&tail_OPR1,temp_L1->data);
        }
        // Remove leading zeros from temporary dividend
        remove_pre_zeros(&head_OPR1,&tail_OPR1);
    }
}
