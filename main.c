/*Kareen Elias Kamel
1230509
section:1*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct node {
int taskID;
char taskName[50];
char taskDate[50];
int toPerform;
float taskDuration;
struct node *left;
struct node *right;
};
typedef struct node * BST;
BST Insert( int id,char taskName[], char taskDate[], float taskDuration,BST T ){
    if(id==0)
        return T;

if( T == NULL){
T = (struct node*)malloc( sizeof( struct node ) );
if( T == NULL)

printf("Out of space");

else
{

T->taskID=id;
strcpy(T->taskName, taskName);
strcpy(T->taskDate, taskDate);
T->taskDuration = taskDuration;
T->toPerform=0;
T->left = T->right = NULL;

}

}else if( id< T->taskID )

T->left = Insert( id,taskName,taskDate,taskDuration, T->left);

else if( id> T->taskID)

T->right = Insert( id,taskName,taskDate,taskDuration, T->right );


return T;
 }
BST InsertDUE( int id,char taskName[], char taskDate[], float taskDuration,int toperform,BST T ){
    if(taskDuration==0)
        return T;

if( T == NULL){

T = (struct node*)malloc( sizeof( struct node ) );
if( T == NULL)

printf("Out of space");

else
{

T->taskID=id;
strcpy(T->taskName, taskName);
strcpy(T->taskDate, taskDate);
T->taskDuration = taskDuration;
T->toPerform=toperform;
T->left = T->right = NULL;
}
}else if( taskDuration< T-> taskDuration )

T->left = InsertDUE( id,taskName,taskDate,taskDuration,toperform, T->left);

else if(taskDuration>T-> taskDuration)

T->right = InsertDUE( id,taskName,taskDate,taskDuration,toperform ,T->right);


return T;
 }
BST readFile(BST T)
{
    FILE*input = fopen("tasks.txt", "r");
    if (input == NULL)
    {
        printf("There is error in loading UNPERFORMED TASKS\n");
        return T;
    }

    char lines[250];
   int id;
   char name[100];
   char date [50];
   double time;
   while (fgets(lines, sizeof(lines), input))
    {

        char* token = strtok(lines, "#");
        if (token)
        {
           id= atoi(token);
        }
        token = strtok(NULL, "#");
        if(token)
        {
            strcpy(name,token);
               toLowerCase(name);

        }
        token = strtok(NULL, "#");
        if(token)
        {
            strcpy(date,token);
        }
        token = strtok(NULL, "#");
        if(token)
        {
       time= atof(token);
        }
     T=Insert(id,name,date,time,T);
    }
    fclose(input);
    printf("unPerformedTasks are loaded\n");
return T;
}
void  printTree(BST T) {
if (T == NULL) {
    printf("The tree is empty.\n");
    return;
    }

    if (T->left != NULL) {
        printTree(T->left);
    }

    printf("TASK ID: %d, TASK NAME: %s, TASK DUE DATE: %s, TASK DURATION: %.2f\n",T->taskID, T->taskName, T->taskDate, T->taskDuration);

    if (T->right != NULL) {
        printTree(T->right);
    }}

void printperformedTree(BST T,int *count){
if (T == NULL) {
    return;
    }
    printperformedTree(T->left,count);
if (T->toPerform==1){
    printf("TASK ID: %d, TASK NAME: %s, TASK DUE DATE: %s, TASK DURATION: %.2f\n",T->taskID, T->taskName, T->taskDate, T->taskDuration);
(*count)++;
}
printperformedTree(T->right,count);

}
void  printUnPerformedTree(BST T) {
if (T == NULL) {
    return;
    }
printUnPerformedTree(T->left);
if (T->toPerform==0){
printf("TASK ID: %d, TASK NAME: %s, TASK DUE DATE: %s, TASK DURATION: %.2f\n",T->taskID, T->taskName, T->taskDate, T->taskDuration);
}
printUnPerformedTree(T->right);

}
// for id
BST Find( int X, BST T ){

if( T == NULL)
return NULL;

else if( X < T->taskID )

return Find( X, T->left );

else if( X > T->taskID )

return Find( X, T->right );

else

return T;

}
BST FindName(char Name[], BST T) {
    if (T == NULL)
        return NULL;

    int toCompare = strcmp(Name, T->taskName);

    if (toCompare == 0)
        return T;
    else if (toCompare < 0)
       T= FindName(Name, T->left);
    else
      T= FindName(Name, T->right);

  return T;

}
BST InsertName(int id, char taskName[], char taskDate[], float taskDuration, BST T) {
    if (T == NULL) {
        T = (struct node*)malloc(sizeof(struct node));
        if (T == NULL) {
            printf("Out of space!\n");
        } else {
            T->taskID = id;
            strcpy(T->taskName, taskName);
            strcpy(T->taskDate, taskDate);
            T->taskDuration = taskDuration;
            T->left = T->right = NULL;

        }
    } else {
        int toCompare = strcmp(taskName, T->taskName);

        if (toCompare < 0) {
            T->left = InsertName(id, taskName, taskDate, taskDuration, T->left);
        } else if (toCompare > 0) {
            T->right = InsertName(id, taskName, taskDate, taskDuration, T->right);
        }
    }
    return T;
}

BST FindMin( BST T )
{

    if( T == NULL)
        return NULL;

    else if( T -> left == NULL)

        return T;

    else

        return FindMin( T->left );

}
BST Delete( int X, BST T )
{
    BST TmpCell;

    if( T == NULL )
        printf( "ID not found\n" );
    else if( X < T->taskID )
        T->left = Delete( X, T->left );
    else if( X > T->taskID)
        T->right = Delete( X, T->right );
    else {
            if( T->left && T->right )
        {
            TmpCell = FindMin( T->right );
            T-> taskID= TmpCell->taskID;
            strcpy(T->taskName, TmpCell->taskName);
            strcpy(T->taskDate, TmpCell->taskDate);
            T->taskDuration = TmpCell->taskDuration;
            T->toPerform = TmpCell->toPerform;
            T->right = Delete( T->taskID, T->right );
        }

        else
        {
            TmpCell = T;
            if( T->left == NULL )
                T = T->right;
            else if( T->right == NULL )
                T = T->left;

            free( TmpCell );
        }}

return T;
}

BST MakeEmpty(BST T ){

if( T != NULL ){

MakeEmpty( T->left );
MakeEmpty( T->right );
free( T );

}
return NULL;

}
BST restructureByName(BST T,BST TreeName){
if(T==NULL){
    return TreeName;
}
TreeName=InsertName(T->taskID,T->taskName,T->taskDate, T->taskDuration,TreeName);
TreeName=restructureByName(T->left,TreeName);
TreeName=restructureByName(T->right,TreeName);

return TreeName;
}


void dateTurn (char date[], int *day,int *month,int *year){
    char temp[50];
    strcpy(temp, date);

     char* token = strtok(temp, "/");
        if (token)
        {
          * day= atoi(token);
        }
   token = strtok(NULL, "/");
     if (token)
        {
          * month= atoi(token);
        }
    token = strtok(NULL, "/");
           if (token)
        {
        * year= atoi(token);
        }

}
int comparingDates(int day1, int month1, int year1, int day2, int month2, int year2){
     if (year1 != year2)
        return year1 - year2;
    else if (month1 != month2)
        return month1 - month2;
    else
        return day1 - day2;
}
int searchForDate(BST T, char taskDate[]) {
    if (T == NULL) {
        return 0;
    }

    if (T->taskDate != NULL && strcmp(T->taskDate, taskDate) == 0) {
        return 1;
    }

    if (searchForDate(T->left, taskDate)) {
        return 1;
    }
    if (searchForDate(T->right, taskDate)) {
        return 1;
    }

    return 0;
}

BST InsertDate(int id, char taskName[], char taskDate[], float taskDuration,int toperform, BST T) {
    if (T == NULL) {
        T = (struct node*)malloc(sizeof(struct node));
        if (T == NULL) {
            printf("Out of space!\n");
        } else {
            T->taskID = id;
            strcpy(T->taskName, taskName);
            strcpy(T->taskDate, taskDate);
            T->taskDuration = taskDuration;
            T->toPerform=toperform;
            T->left = T->right = NULL;
        }
    }
    else {
        int day1, month1, year1;
        int day2, month2, year2;

        dateTurn(taskDate, &day1, &month1, &year1);
      dateTurn(T->taskDate, &day2, &month2, &year2);

        if (comparingDates(day1,month1,year1,day2,month2,year2) < 0) {
            T->left = InsertDate(id, taskName, taskDate, taskDuration,toperform, T->left);
        } else  {
            T->right = InsertDate(id, taskName, taskDate, taskDuration,toperform, T->right);
        }

    }

    return T;
}
int searchForDuration(BST T, float Duration ) {
    if (T == NULL) {
        return 0;
    }

    if (T->taskDuration==Duration){
        return 1;
    }

    if (searchForDuration(T->left,Duration)) {
        return 1;
    }
    if (searchForDuration(T->right,Duration )) {
        return 1;
    }

    return 0;
}
BST restructureByDate(BST T, BST TreeDate) {
    if (T == NULL)
        return TreeDate;
    TreeDate = restructureByDate(T->left, TreeDate);
    char newDate[50];
    strcpy(newDate, T->taskDate);

    if (TreeDate != NULL) {
        while (searchForDate(TreeDate, newDate)) {
            printf("You Entered THE WRONG DUE DATE (%s) for the %s\n",newDate,T->taskName);
            printf("please reenter new time to perform your task\n");
            scanf("%s", newDate);
        }
    }

    TreeDate = InsertDate(T->taskID, T->taskName, newDate, T->taskDuration,T->toPerform, TreeDate);
    TreeDate = restructureByDate(T->right, TreeDate);

    return TreeDate;
}

BST restructureByDuration(BST T,BST TreeDuration){
if(T==NULL){
    return TreeDuration;
}
TreeDuration=restructureByDuration(T->left,TreeDuration);
float duration=T->taskDuration;

    if (TreeDuration != NULL) {
        while (searchForDuration(TreeDuration,duration)) {
            printf("You Entered THE WRONG DUE Time (%.2f) for the %s\n",duration,T->taskName);
            printf("please reenter new date\n");
            scanf("%f",&duration);
        }
    }
TreeDuration=InsertDUE(T->taskID,T->taskName,T->taskDate,duration,T->toPerform,TreeDuration);
TreeDuration=restructureByDuration(T->right,TreeDuration);

return TreeDuration;
}
int treeHeight(BST T) {
    int max;
    if (T == NULL)
        return -1;
    else {
        int leftH= treeHeight(T->left);
        int rightH = treeHeight(T->right);
     if (leftH>rightH)
      max=leftH;
     else
       max=rightH;

    }
         return max+1;
}
int treeLeaves(BST T){
    int count=0;
    if (T==NULL){
       return 0;
    }
    if (T->left==NULL&&T->right==NULL){
        return 1;
    }
    return treeLeaves(T->left)+treeLeaves(T->right);
}
int internalNodes(BST T){
if(T==NULL||(T->left==NULL&&T->right==NULL)){
    return 0;
    }
    else
        return internalNodes(T->left)+ internalNodes(T->right)+1;

}
int treeSize(BST T){
    if(T==NULL)
        return 0;
    else
        return  treeSize(T->left)+ treeSize(T->right)+1;
}

void toLowerCase(char word[]) {
    while (*word) {
        if (*word >= 'A' && *word <= 'Z') {
           * word = *word + 32;
        }
        word++;
    }
}
BST performTask(int id,BST T ){
   if (T==NULL){
    return NULL;
   }
   BST temp=T;
   temp=Find(id,T);
   if(temp==NULL){
    printf("The ID does not Exit\n");
    return T;
    }
  else {
    if (temp->toPerform==1)
    printf("The task is already performed\n");
    else{
         temp->toPerform=1;
         printf("The task has performed successfully\n");
    }
   }

    return T;
}

int main()
{
  BST UnperformedTasks = NULL;
  BST RestructureTasks=NULL;
   int option;
    while (option!=10)
    {
        printf("Please choose from the Menue\n");
        printf("1-Load Tasks File\n2-Add a New Task\n3-Delete a Task\n4-Search for a Task\n5-Perform a Task\n");
        printf("6-View Unperformed Tasks \n7-View Performed Tasks\n8-Restructure the Tasks BST\n9-View the tasks BST info\n10-Exit\n");
        scanf("%d",&option);
        switch(option)
        {
        case 1:{
            UnperformedTasks=readFile(UnperformedTasks);
            printTree(UnperformedTasks);
            break;}
        case 2:
            printf("Enter the data for the Task\n");
            int id;
            printf("Enter the ID\n");
            scanf("%d",&id);
            BST temp =Find(id,UnperformedTasks);
            if (temp==NULL){
            char name[100];
            printf("Enter the Task Name\n");
            gets(name);
            gets(name);
            toLowerCase(name);
            char Date[100];
            printf("Enter the the date\n");
            gets(Date);
            printf("Enter how much time you need\n");
            double  time;
            scanf("%lf",&time);
             UnperformedTasks = Insert (id,name,Date,time,UnperformedTasks);
            printf("A New Task Has Inserted\n");
            }
            else {
                printf("There is a task with this id\n");
            }

           break;

           case 3:{
                  int ID;
                  printf("Enter the id for the task you want to remove");
                  scanf("%d",&ID);
                  UnperformedTasks=Delete(ID,UnperformedTasks);
                  printTree(UnperformedTasks);
                  break;
           }

       case 4:{
            BST found=NULL;
            char name[50];
            printf("Please Enter The Task Name");
            gets(name);
            gets(name);
            toLowerCase(name);
             RestructureTasks = MakeEmpty(RestructureTasks);
            RestructureTasks=restructureByName(UnperformedTasks,RestructureTasks);
            found= FindName(name,RestructureTasks);
            if (found != NULL)
            {

                printf("TASK ID: %d, TASK NAME: %s, TASK DUE DATE: %s, TASK DURATION: %.2f\n",
                       found->taskID, found->taskName, found->taskDate, found->taskDuration);
            }
            else
            {
                printf("The Task is not found.\n");
            }
            break;
            }
    case 5:{
            int id;
            printf("Enter the ID\n");
            scanf("%d",&id);
            UnperformedTasks=performTask(id,UnperformedTasks);
            break;
            }
        case 6:
        printUnPerformedTree(UnperformedTasks);
            break;
        case 7:{
            int count=0;
            if(UnperformedTasks!=NULL){
              printperformedTree(UnperformedTasks,&count);
              if(count==0)
                printf("there is no performed tasks\n");
              }
              else{
                printf("Te BST IS EMPTY");
              }

            break;}
        case 8:{
            int chioce;
            printf("Enter your choice to rebuild the Tree\n1)Task Name\n2)Task date\n3)Task duration\n");
            scanf("%d",&chioce);
        if (chioce==1){
        RestructureTasks = MakeEmpty(RestructureTasks);
       RestructureTasks=restructureByName(UnperformedTasks,RestructureTasks);
      if (RestructureTasks!=NULL){
          printTree(RestructureTasks);
      }
      else{
        printf("The Restructured Tree is Empty\n");
      }}
      else if (chioce==2){
        RestructureTasks = MakeEmpty(RestructureTasks);
        RestructureTasks=restructureByDate(UnperformedTasks,NULL);
      if (RestructureTasks!=NULL){
          printTree(RestructureTasks);
      }
      else{
        printf("The  Restructured Tree is Empty\n");
      }}
      else if (chioce==3){
        RestructureTasks = MakeEmpty(RestructureTasks);
         RestructureTasks=restructureByDuration(UnperformedTasks,RestructureTasks);
      if (RestructureTasks!=NULL){
          printTree(RestructureTasks);
      }
      else{
        printf("The Restructured Tree is Empty\n");
      }
      }
      else{
            printf("Enter Other Choice");
      }
            break;
            }
        case 9:
            printf("View the tasks BST info ");
            printf("The tree height is : %d\n",treeHeight(UnperformedTasks));
            printf("The tree size is : %d\n",treeSize(UnperformedTasks));
            printf("the number of leaves for the tree is:%d\n",treeLeaves(UnperformedTasks));
            printf("the number of internal noder for the tree is :%d\n",internalNodes(UnperformedTasks));
               break;
        case 10 :
            printf("Exiting the System...\n");
            break;
        default :
            printf("choose other option!!\n");
        }

    }

    return 0;
}
