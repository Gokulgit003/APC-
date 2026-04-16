#include "apc.h"

// Function definitions
int cla_validation(int argc, char *argv[])
{
    //check the argument count
    if(argc!=4)
    {
        printf("Error: Invalid Arguments\n");
        printf("Usage: ./a.out <operand1> <operator> <operator2>\n");
        return FAILURE;
    }
    //check the length of second index of arguments
    if(strlen(argv[2])!=1)
    {
        printf("Error: Invalid Operator\n");
        return FAILURE;
    }
    //check the second index of arguments is operator or not
    if(argv[2][0]!='+' && argv[2][0]!='-' && argv[2][0]!='x' && argv[2][0]!='X' && argv[2][0]!='/')
    {
        printf("Error: Unsupported Operator\n");
        return FAILURE;
    }
    //validating operand 1
    int i=0;
    //skip sign, if 0th index of operand1 is '-' or '+' increment the i
    if(argv[1][i]=='-' || argv[1][i]=='+')  
    {
        i++;
    }
    //check operand 1 contains only digits or not
    while(argv[1][i])
    {
        if(argv[1][i]<'0' || argv[1][i]>'9')
        {
            printf("Error: Operand1 Only contains numeric characters");
            return FAILURE;
        }
        i++;
    }
    //validating operand 2
    i=0;
    //skip sign if present
    if(argv[3][i]=='-' || argv[3][i]=='+')
    {
        i++;
    }
    //check operand 2 contains only digits or not
    while(argv[3][i])
    {
        if(argv[3][i]<'0' && argv[3][i]>'9')
        {
            printf("Error: Operand2 Only contains numeric characters");
            return 0;
        }
        i++;
    }
    return SUCCESS;
}

void create_list(char *opr, node **head, node **tail)
{
    int i=0;
    //skip sign character
    if(opr[i]=='-' || opr[i]=='+')
    {
        i++;
    }
    //insert the each digit into the list
    while(opr[i])
    {
        int digit=opr[i]-'0';
        //each digit insert into the last
        insert_last(head,tail,digit);
        i++;
    }
}

//insert node at the end of doubly linked list
int insert_last(node **head, node **tail, int data)
{
    node *new=malloc(sizeof(node));
    new->data=data;
    new->next=NULL;
    new->prev=NULL;
    //if list is empty
    if(*head==NULL)
    {
        *head=*tail=new;
    }
    else
    {
        (*tail)->next=new;
        new->prev=(*tail);
        (*tail)=new;
    }
    return SUCCESS;
}

//insert node at the first of doubly linked list 
int insert_first(node **head, node **tail, int data)
{
    node *new=malloc(sizeof(node));
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    //if list if empty
    if(*head==NULL)
    {
        *head=*tail=new;
    }
    else
    {
        new->next=(*head);
        (*head)->prev=new;
        (*head)=new;
    }
    return SUCCESS;
}

//remove zeros occurring from the leading
void remove_pre_zeros(node **head,node **tail)
{
    while(*head!=NULL && (*head)->data==0)
    {
        node *temp=*head;
        *head=(*head)->next;
        free(temp);
        if(*head!=NULL)
        {
            (*head)->prev=NULL;
        }
    }
    //if all digits are zero, make it as list is 0
    if(*head==NULL)
    {
        insert_last(head,tail,0);
    }
}

//find the length of the list
int list_len(node *head)
{
    int count=0;
    while(head!=NULL)
    {
        count++;
        head=head->next;
    }
    return count;
}

//compare the two lists represented as linked lists
int compare_list(node *head1, node *head2)
{
    int list1_len=list_len(head1);
    int list2_len=list_len(head2);
    //compare based on the length, if list1 is greater return operand 1
    if(list1_len > list2_len)
    {
        return OPERAND1;
    }
    //if list2 is greater return operand 2
    else if(list1_len < list2_len)
    {
        return OPERAND2;
    }
    else
    {
        //if both the length of lists are equal, compare digit by digit
        node *temp1=head1;
        node *temp2=head2;
        for(int i=0;i<list1_len;i++)
        {
            if(temp1->data > temp2->data)
            {
                return OPERAND1;
            }
            else if(temp1->data < temp2->data)
            {
                return OPERAND2;
            }
            else
            {
                temp1=temp1->next;
                temp2=temp2->next;   
            }
        }
    }
    return SAME;
}

//print the result list
void print_list(node *head)
{
    if(head==NULL)
    {
        printf("Error: List is Empty\n");
    }
    else
    {
        while(head!=NULL)
        {
            printf("%d",head->data);
            head=head->next;
        }
    }
}

//delete list
int delete_list(node **head, node **tail)
{
    if(*head==NULL)
    {
        return FAILURE;
    }
    node *temp=*head;
    while(temp!=NULL)
    {
        *head=(*head)->next;
        free(temp);
        temp=*head;
    }
    *tail=NULL;
    return SUCCESS;
}
