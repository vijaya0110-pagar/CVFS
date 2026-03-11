//////////////////////////////////////////////////////////////////////////////
//
//      Header File Inclusion
//
//////////////////////////////////////////////////////////////////////////////
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<stdbool.h>
#include<string.h>

//////////////////////////////////////////////////////////////////////////////
//
//      User Defined Macros
//
//////////////////////////////////////////////////////////////////////////////

//Maximum file Size that we allow in the project

#define MAXFILESIZE 50

#define MAXOPENFILES 20

#define MAXINODE 5

#define READ 1
#define WRITE 2
#define EXECUTE 4

#define START 0
#define CURRENT 1
#define END 2

#define EXECUTE_SUCCESS 0

#define REGULERFILE 1       //.TXT FILE
#define SPACIALFILE 2


//////////////////////////////////////////////////////////////////////////////
//
//      User Defined Macros for error handeling
//
//////////////////////////////////////////////////////////////////////////////

#define ERR_INVALID_PARAMETER -1

#define ERR_NO_INODES -2

#define ERR_FILE_ALREADY_EXIST -3          //CHECK BEFORE CREATE
#define ERR_FILE_NOT_EXIST -4             //CHECK WHILE OPEN

#define ERR_PERMISSION_DENIED -5

#define ERR_INSUFFICIENT_SPACE -6
#define ERR_INSUFFICIENT_DATA -7

#define ERR_MAX_FILE_OPEN -8

//////////////////////////////////////////////////////////////////////////////
//
//      User Defined Structures
//
//////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////
//
//      Structure Name :    BootBlock
//      Description    :    Holds the information to boot the Operating System
//
//////////////////////////////////////////////////////////////////////////////
struct BootBlock
{
    char Information[100];
};

//////////////////////////////////////////////////////////////////////////////
//
//      Structure Name :    SuperBlock
//      Description    :    Holds the information about the File System
//
//////////////////////////////////////////////////////////////////////////////
struct SuperBlock
{
    int TotalInodes;
    int FreeInodes;
};

//////////////////////////////////////////////////////////////////////////////
//
//      Structure Name :    Inode
//      Description    :    Holds the information to about the File
//
//////////////////////////////////////////////////////////////////////////////
#pragma pack(1)
struct Inode
{
    char FileName[20];
    int InodeNumber;
    int FileSize;
    int ActualFileSize;
    int FileType;
    int ReferenceCount;     
    int Permission;
    char *Buffer;           
    struct Inode* next;
};
typedef struct Inode INODE;
typedef struct Inode* PINODE;
typedef struct Inode** PPINODE;
//////////////////////////////////////////////////////////////////////////////
//
//      Structure Name :    FileTable
//      Description    :    Holds the information about opened file
//
//////////////////////////////////////////////////////////////////////////////
struct FileTable
{
    int ReadOffset;
    int WriteOffset;
    int Mode;
    PINODE ptrinode;
};
typedef FileTable FILETABLE;
typedef FileTable* PFILETABLE;

//////////////////////////////////////////////////////////////////////////////
//
//      Structure Name :    UAREA
//      Description    :    Holds the information about process file
//
//////////////////////////////////////////////////////////////////////////////
struct UAREA
{
    char ProcessName[20];
    PFILETABLE UFDT[MAXOPENFILES];
};

//////////////////////////////////////////////////////////////////////////////
//
//      Global varialbles or objects used in the project      
//
//////////////////////////////////////////////////////////////////////////////

BootBlock bootobj;
SuperBlock superobj;
UAREA uareaobj;

PINODE head = NULL;

//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     InitialiseUAREA
//      Description   :     It is used to initialise UAREA members
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     13/01/2026
//
//////////////////////////////////////////////////////////////////////////////
void InitialiseUAREA()
{
    strcpy(uareaobj.ProcessName,"Myexe");

    int i = 0;
    for(i = 0; i < MAXOPENFILES; i++)
    {
        uareaobj.UFDT[i] = NULL;
    }
    printf("Marvellous CVFS : UAREA gets initialised succesfully\n");


}

//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     InitialiseSuperBlock
//      Description   :     It is used to initialise SuperBlock members
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     13/01/2026
//
//////////////////////////////////////////////////////////////////////////////

void InitialiseSuperBlock()
{
    superobj.FreeInodes = MAXINODE;
    superobj.TotalInodes = MAXINODE;

    printf("Marvellous CVFS : Super block gets initialised succesfully\n");
}

//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     CreateDILB
//      Description   :     It is used to create LinkedList of Inodes
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     13/01/2026
//
//////////////////////////////////////////////////////////////////////////////
void CreateDILB()
{
    int i = 1;
    PINODE newn = NULL;
    PINODE temp = head;

    for(i = 1; i <= MAXINODE; i++)
    {
        newn = (PINODE)malloc(sizeof(INODE));

        strcpy(newn->FileName,"\0");
        newn->InodeNumber = i;
        newn->FileSize = 0;
        newn->ActualFileSize = 0;
        newn->ReferenceCount = 0;
        newn->FileType = 0;
        newn->Permission = 0;
        newn->Buffer =NULL;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
        newn->next = NULL;

        if(temp == NULL)        //LL is empty
        {
            head = newn;
            temp = head;
        }
        else                      //LL contains at least one node
        {
            temp->next = newn;
            temp = temp->next;
        }
        
    }
    printf("Marvellous CVFS : DILB created Succesfully\n");
   
}
//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     StartAuxillaryDataInitilisation
//      Description   :     It is used to call all such function which are used to initilised auxillary data
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     13/01/2026
//
//////////////////////////////////////////////////////////////////////////////
void StartAuxillaryDataInitilisation()
{
    strcpy(bootobj.Information,"Booting Process of Marvellous CVFS Done");

    printf("%s\n",bootobj.Information);

    InitialiseSuperBlock();
    CreateDILB();
    InitialiseUAREA();
    printf("Marvellous CVFS : Auxillary Data Succesfully\n");
}

//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     DisplayHelp
//      Description   :     It is used to Display the Help page
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     14/01/2026
//
//////////////////////////////////////////////////////////////////////////////
void DisplayHelp()
{
    printf("-----------------------------------------------------\n");
    printf("---------------Marvellous CVFS Help Page-------------\n");
    printf("-----------------------------------------------------\n");

    printf("man    : It is ued to display manual page\n");
    printf("clear  : It is used to clear the terminal\n");
    printf("creat  : It is used to create new file\n");
    printf("write  : It is used to write data into file\n");
    printf("read   : It is used to read the data from the file\n");
    printf("stat   : It is used to display statistical information\n");
    printf("unlink : It is used to delete the file\n");
    printf("exit   : It is used to terminate Marvellous CVFS\n");

    printf("-----------------------------------------------------\n");



}

//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     ManPageDisplay
//      Description   :     It is used to display man page
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     14/01/2026
//
//////////////////////////////////////////////////////////////////////////////
void ManPageDisplay(char Name[])
{
    if(strcmp("ls",Name) == 0)
    {
        printf("About : It is used to list the names of all files\n");
        printf("Usage : ls\n");
    }
    else if(strcmp("man",Name) == 0)
    {
        printf("About : It is used to display manual page\n");
        printf("Usage : man command_name\n");
        printf("command _name : It is the name of command\n");
    }
    else if(strcmp("exit",Name) == 0)
    {
        printf("About : It is used to terminate shell\n");
        printf("Usage : exit\n");
    }
    else if(strcmp("clear",Name) == 0)
    {
        printf("About : It is used to clear the shell\n");
        printf("Usage : clear\n");
    }
    else
    {
        printf("No manual entry for %s\n",Name);
    }
}
//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     IsFileExist
//      Description   :     It is used to check whether file is allredy exist or not
//      Input         :     It accepts file name
//      Output        :     It returns the true or false 
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     16/01/2026
//
//////////////////////////////////////////////////////////////////////////////
bool IsFileExist(
                     char *name             //file name
                )
{
    PINODE temp = head;
    bool bFlag = false;

    while(temp != NULL)
    {
        if(strcmp(name,temp->FileName) == 0 && (temp->FileType == REGULERFILE))
        {
            bFlag = true;
            break;
        }
        temp = temp->next;
    }
    return bFlag;
}
//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     CreateFile
//      Description   :     It is used to create new reguler file
//      Input         :     It accepts file name and permission
//      Output        :     It returns the file descripter
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     16/01/2026
//
//////////////////////////////////////////////////////////////////////////////

int CreateFile(
                    char *name,                     //name of new file
                    int permission                  //permission for that file
)
{
    PINODE temp = head;
    int i = 0;


    printf("Total number of Inodes remaining : %d\n",superobj.FreeInodes);
//FILTERS
    // if name is missing
    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }
    
    // if the permission value is wrong
    // permission -> 1 -> READ
    // permission -> 2 -> WRITE
    // permission -> 3 -> READ + WRITE
    if(permission < 1 || permission > 3)
    {
        return ERR_INVALID_PARAMETER;
    }

    //If the Inodes are full
    if(superobj.FreeInodes == 0)
    {
        return ERR_NO_INODES;
    }
    //If File is allready present
    if(IsFileExist(name) == true)
    {
        return ERR_FILE_ALREADY_EXIST;
    }


    //search empty Inode
    while (temp != NULL)
    {
        if(temp->FileType == 0)
        {
            break;
        }
        temp = temp->next;
    }

    // if there is no INODE remain
    if(temp == NULL)
    {
        printf("There is no Inode\n");
        return ERR_NO_INODES;
    }

    //Search for empty UFDT entry
    for(i = 3;i < MAXOPENFILES; i++)    // note : 0,1,2 are reserved
    {
        if(uareaobj.UFDT[i] == NULL)
        {
            break;
        }
    }
    //UFDT is full
    if(i == MAXOPENFILES)
    {
        return ERR_MAX_FILE_OPEN;
    }

    //Allocate memory for file table

    uareaobj.UFDT[i] = (PFILETABLE)malloc(sizeof(FILETABLE));

    //Initilised file table
    uareaobj.UFDT[i]->ReadOffset = 0;
    uareaobj.UFDT[i]->WriteOffset = 0;
    uareaobj.UFDT[i]->Mode = permission;
    
    //Connect file table with INODE

    uareaobj.UFDT[i]->ptrinode = temp;

    // Initilised elements of Inode

   strcpy(uareaobj.UFDT[i]->ptrinode->FileName,name);
   uareaobj.UFDT[i]->ptrinode->FileSize = MAXFILESIZE;
   uareaobj.UFDT[i]->ptrinode->ActualFileSize = 0;
   uareaobj.UFDT[i]->ptrinode->FileType = REGULERFILE;
   uareaobj.UFDT[i]->ptrinode->ReferenceCount = 1;
   uareaobj.UFDT[i]->ptrinode->Permission = permission;
   // Allocate memory for file data
   uareaobj.UFDT[i]->ptrinode->Buffer = (char *)malloc(MAXFILESIZE);

   superobj.FreeInodes--;

   // return file descripter
   return i;

}

//////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     LsFile()
//      Description   :     It is used to list all  file
//      Input         :     Nothing
//      Output        :     Nothing
//      Auther        :     Vijaya Prakash Pagar
//      Date          :     16/01/2026
//
//////////////////////////////////////////////////////////////////////////////
// ls -l
void LsFile()
{
    PINODE temp = head;
    
    printf("-----------------------------------------------------\n");
    printf("---------Marvellous CVFS Files Information-----------\n");
    printf("-----------------------------------------------------\n");
    while (temp != NULL)
    { 
        if(temp->FileType != 0)
        {
            printf("%d\t%s\t%d\n",temp->InodeNumber,temp->FileName,temp->ActualFileSize);
        }
             temp = temp->next;
    }
    printf("-----------------------------------------------------\n");

}
/////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     UnLinkFile()
//      Description   :     It is used to delete the file
//      Input         :     file name
//      Output        :     Nothing
//      Auther        :     vijaya prakash pagar
//      Date          :     22/01/2026
//
//////////////////////////////////////////////////////////////////////////////

int UnlinkFile(
        char *name
)
{
    int i=0;
    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;

    }
    if(IsFileExist(name)==false)
    {
        return ERR_FILE_NOT_EXIST;
    }

    //travel the ufdt
    for(i=0;i<MAXOPENFILES;i++)
    {
        if(uareaobj.UFDT[i]!=NULL)
        {
            if(strcmp(uareaobj.UFDT[i]->ptrinode->FileName,name)==0)
            {
                //Deallocate memory of buffer
                free(uareaobj.UFDT[i]->ptrinode->Buffer);
                uareaobj.UFDT[i]->ptrinode->Buffer=NULL;

                //reset all values of inode
                //dont deallocate memory of inode
                uareaobj.UFDT[i]->ptrinode->FileSize=0;
                uareaobj.UFDT[i]->ptrinode->ActualFileSize=0;
                uareaobj.UFDT[i]->ptrinode->FileType=0;
                uareaobj.UFDT[i]->ptrinode->ReferenceCount=0;
                uareaobj.UFDT[i]->ptrinode->Permission=0;
                memset(uareaobj.UFDT[i]->ptrinode->FileName ,'\0',sizeof(uareaobj.UFDT[i]->ptrinode->FileName));
                //dealloacate memory of file table.
                free(uareaobj.UFDT[i]);
                //set null to ufdt
                uareaobj.UFDT[i]=NULL;
                //increment free inode count;
                superobj.FreeInodes++;
                break; ///IMP

            }//end of if
        }//end of if
    }//end of for
    return EXECUTE_SUCCESS;
}//end of function

/////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     WriteFile()
//      Description   :     It is used to write the data in to the file
//      Input         :     file decriptor,addres of buffer which contains of data,size of data that we want to write
//      Output        :     Number of bytes Succesfully return
//      Auther        :     vijaya prakash pagar
//      Date          :     22/01/2026
//
//////////////////////////////////////////////////////////////////////////////

int Writefile(
        int fd,
        char *data,
        int size
)
{
    printf("file descriptor :%d\n",fd);
    printf("data that we want to write :%s\n",data);
    printf("Number of bytes that we want to write :%d\n",size);
    //  invalid FD
    if(fd < 0 || fd > MAXOPENFILES)
    {
        return ERR_INVALID_PARAMETER;
    }
    // fd points to null
    if(uareaobj.UFDT[fd] == NULL)
    {
        return ERR_FILE_NOT_EXIST;
    }
    //there is no permission to write
    if(uareaobj.UFDT[fd]->ptrinode->Permission < WRITE)
    {
        return ERR_PERMISSION_DENIED;
    }
    // insuffcient place
    if((MAXFILESIZE - uareaobj.UFDT[fd]->WriteOffset) < size)
    {
        return ERR_INSUFFICIENT_SPACE;
    }
    //wrute the data into the file
    strncpy(uareaobj.UFDT[fd]->ptrinode->Buffer + uareaobj.UFDT[fd]->WriteOffset,data,size);
    //update the write offset

    uareaobj.UFDT[fd]->WriteOffset = uareaobj.UFDT[fd]->WriteOffset+size;

    //update the actual file size;
    uareaobj.UFDT[fd]->ptrinode->ActualFileSize=uareaobj.UFDT[fd]->ptrinode->ActualFileSize+size;
    return size;
}

/////////////////////////////////////////////////////////////////////////////
//
//      Function Name :     ReadFile()
//      Description   :     It is used to read the data from the file
//      Input         :     file decriptor,addres of empty buffer which contains of data,size of data that we want to read
//      Output        :     Number of bytes Succesfully read
//      Auther        :     vijaya prakash pagar
//      Date          :     22/01/2026
//
//////////////////////////////////////////////////////////////////////////////
int ReadFile(
    int fd,
    char *data,
    int size
)
{
    //invaled fd
    if(fd < 0 || fd >MAXOPENFILES)
    {
        return ERR_INVALID_PARAMETER;
    }
    if(data == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }
    if(size <=0)
    {
        return ERR_INVALID_PARAMETER;
    }
    if(uareaobj.UFDT[fd]==NULL)
    {
        return ERR_FILE_NOT_EXIST;
    }
    //filter for  permission
    if(uareaobj.UFDT[fd]->ptrinode->Permission < READ)
    {
        return ERR_PERMISSION_DENIED;
    }
    //Insuffcient data
    if((MAXFILESIZE - uareaobj.UFDT[fd]->ReadOffset ) <size)
    {
        return ERR_INSUFFICIENT_DATA;
    }

    //Read the data 
    strncpy(data,uareaobj.UFDT[fd]->ptrinode->Buffer + uareaobj.UFDT[fd]->ReadOffset,size);
    uareaobj.UFDT[fd]->ReadOffset= uareaobj.UFDT[fd]->ReadOffset+ size;
    return size;
}

//////////////////////////////////////////////////////////////////////////////
//
//      Entry Point Function of the Project
//
//////////////////////////////////////////////////////////////////////////////
int main()
{
    char str[80] = {'\0'};
    char Command[5][20] = {{'\0'}};
    char Inputbuffer[MAXFILESIZE]={'\0'};
    char *EmptyBuffer=NULL;
    int iCount = 0;
    int iRet = 0;

    StartAuxillaryDataInitilisation();

    printf("-----------------------------------------------------\n");
    printf("---------Marvellous CVFS Started Succesfully---------\n");
    printf("-----------------------------------------------------\n");


    //Infinite Listening Shell
    while (1)
    {
        fflush(stdin);

        strcpy(str,"");

        printf("\nMarvellous CVFS : > ");
        fgets(str,sizeof(str),stdin);    

        iCount = sscanf(str,"%s %s %s %s %s",Command[0],Command[1],Command[2],Command[3],Command[4]);
       
        fflush(stdin);

        if(iCount == 1)
        {
            // Marvellous CVFS : > exit
            if(strcmp("exit",Command[0]) == 0)
            {
                printf("Thank you for using Marvellous CVFS\n");
                printf("Deallocating all the allocated resources");

                break;
            } 
            // Marvellous CVFS : > ls
            else if(strcmp("ls",Command[0]) == 0)
            {
                LsFile();
            } 
            // Marvellous CVFS : > help
            else if(strcmp("help",Command[0]) == 0)
            {
                DisplayHelp();
            } 
            // Marvellous CVFS : > clear
            else if(strcmp("clear",Command[0]) == 0)
            {
                #ifdef _WIN32
                    system("cls");
                #else
                    system("clear");
                #endif
            }
        } // End of Else if 1
        else if(iCount == 2)
        {
            // Marvellous CVFS : > man ls
            if(strcmp("man",Command[0]) == 0)
            {
                ManPageDisplay(Command[1]);
            }   
            // Marvellous CVFS : > unlink Demo.txt
            if(strcmp("unlink",Command[0]) == 0)
            {
                iRet=UnlinkFile(Command[1]);
                if (iRet== ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid Parameter\n");
                }
                if(iRet ==ERR_FILE_NOT_EXIST)
                {
                    printf("error :unable to delete as there is no such file");

                }
                if(iRet ==EXECUTE_SUCCESS)
                {
                    printf("File get succesfully deleted\n");
                }
            }   

            //Malrvellous CVFS : > write 2
            else if(strcmp("write",Command[0])==0)
            {
                printf("enter the data that we want to write:\n");
                fgets(Inputbuffer,MAXFILESIZE,stdin);
                iRet=Writefile(atoi(Command[1]),Inputbuffer,strlen(Inputbuffer)-1);

                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : invalid parameter\n");
    
                }
                else if(iRet == ERR_FILE_NOT_EXIST)
                {
                    printf("Error :there is no such file \n");
                }
                else if( iRet == ERR_PERMISSION_DENIED)
                {
                    printf("Error :unable to write as there is no permission\n");
                }
                else if(iRet == ERR_INSUFFICIENT_SPACE)
                {
                     printf("Error :unable to write as there is  no space\n");
                }
                else 
                {
                     printf("%d bytes gets written\n",iRet);
                }
            }
            else{
                printf("there is no such command\n");
            }
        } // End of Else if 2
        else if(iCount == 3)
        {
            // Marvellous CVFS : > creat Ganesh.txt 3
            if(strcmp("creat",Command[0]) == 0)
            
            {
                iRet = CreateFile(Command[1],atoi(Command[2]));         // atoi  ->ascci to integer 

                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Unable to Create the file as parameters are invalid\n");
                    printf("Please refer man page\n");              //sugestion
                }

                if(iRet == ERR_NO_INODES)
                {
                    printf("Error : Unable to Create the file as ther is no inode\n");
                }

                if(iRet == ERR_FILE_ALREADY_EXIST)
                {
                    printf("Error : Unable to create file because the file is already present\n");
                }

                if(iRet == ERR_MAX_FILE_OPEN)
                {
                    printf("Error : Unable to create file\n");
                    printf("Max opened files limit reached\n");
                }

                printf("File get succesfully creates with fd %d\n",iRet);
            }
            //Marvellous CVFS : >read 3 10
            if(strcmp("read",Command[0])==0)
            {
                EmptyBuffer=(char *)malloc(sizeof(atoi(Command[2])));

                iRet=ReadFile(atoi(Command[1]) ,EmptyBuffer,atoi(Command[2]));
                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : invalid parameter\n");
                }
                if(iRet == ERR_FILE_NOT_EXIST)
                {
                    printf("Error : File not exist\n");
        
                }
                if(iRet ==ERR_PERMISSION_DENIED)
                {
                    printf("Error : permission denied\n");
                }
                if(iRet == ERR_INSUFFICIENT_DATA)
                {
                    printf("Error :Insufficent darta\n");

                }
                else
                {
                    printf("""Read opeartion is succesfull\n");
                    printf("data form fike is:%s\n",EmptyBuffer);
                    free(EmptyBuffer);
                }
            }
            else 
            {
                printf("there is no such command");
            }
        } // End of Else if 3
        else if(iCount == 4)
        {

        } // End of Else if 4
        else
        {
            printf("Command not Found\n");
            printf("Please refer help option to get more information\n");
        }//End of else
    } //End of While
    
    return 0;
}//End of main