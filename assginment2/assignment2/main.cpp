#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

/* global variables */
FILE* pCsvFile;
FILE* pBinFile;

struct Page {
    char data[4096];
};

struct Student{
    char name[20];
    unsigned ID;
    float score;
    int year;
};

enum error_type
{
    SUCCESS,
    FSEEK_ERROR,
    FWRITE_ERROR,
    FREAD_ERROR,
    BNO_ERROR,
    ERROR,
};

/* assignment functions */
error_type newBlock(int *bNo)
{
    if( fseek(pBinFile, 0 , SEEK_END) != 0) return FSEEK_ERROR;
    long fileSize = ftell(pBinFile);

    int curBlockNum = fileSize/4096;
    *bNo = curBlockNum + 1;

    char temp[4096] = {0,};
    if( fwrite(temp, 4096, 1, pBinFile) != 1) return FWRITE_ERROR;

    return SUCCESS;
}

error_type writeBlock(int bNo, Page* page)
{
    if(bNo<=0) return BNO_ERROR;
    if (fseek(pBinFile, (bNo-1)*4096, SEEK_SET) !=0 ) return FSEEK_ERROR;
    if (fwrite(page->data, 4096, 1, pBinFile) != 1) return FWRITE_ERROR;
    return SUCCESS;
}

error_type readBlock(int bNo, Page* page)
{
    if(bNo<=0) return BNO_ERROR;
    if (fseek(pBinFile, (bNo-1)*4096, SEEK_SET) !=0 ) return FSEEK_ERROR;
    if (fread(page->data, 4096, 1, pBinFile) != 1) return FREAD_ERROR;
    return SUCCESS;
}

error_type printPage(Page* page)
{
    if(page == NULL) return ERROR;

    int bf = (4096 / sizeof(Student));
    for (int i=0; i<bf; i++)
    {
        Student* stud =  (Student*) (page->data+i*(sizeof(Student)));
        if(stud->ID == 0) break;
        cout<<stud->name<<","<<stud->ID<<","<<stud->score<<","<<stud->year<<endl;
    }
    return SUCCESS;
}

int main() {
     int error_no;
     int bf=int(4096/sizeof(Student));

     // open a binary file ¡°data.bin¡± and ¡°data.csv¡±
     pCsvFile = fopen("./data.csv", "r");
     pBinFile = fopen("./data.bin", "wb+");

     if(!pCsvFile)
     {
            cout << "Failed to open data.csv\n";
            return -1;
     }
     if(!pBinFile)
     {
            cout << "Failed to open data.bin\n";
            return -1;
     }

     while(1) {
         Page* aPage=new Page();
         int recordCount = 0;

         for(int i=0;i<bf;i++)
        {
             Student* new_stud=new Student;
             memset(new_stud, 0, sizeof(Student));
             // read one student record from data.csv and break this while if no more record
            char line[100];
            if(fgets(line, 100, pCsvFile) == NULL)
            {
                delete new_stud;
                break;
            }
            char name[20];
            unsigned ID;
            float score;
            int year;
            sscanf(line, "%[^,],%u,%f,%d", name, &ID, &score, &year);

            // in data.csv
            strcpy(new_stud->name, name);
            new_stud->ID=ID; new_stud->score=score; new_stud->year= year;

             // read a student record and append it to page buffer in binary
             memcpy(aPage->data+i*(sizeof(Student)), new_stud, sizeof(Student));
             delete new_stud;
             recordCount++;
         }
         if(recordCount == 0 )
         {
             delete aPage;
             break;
         }

        error_type error_no_newBlock;
        error_type error_no_writeBlock;
        int newBlockNo;
        error_no_newBlock=newBlock(&newBlockNo);
        error_no_writeBlock=writeBlock(newBlockNo, aPage);

        delete aPage;
        // check the error_no, and report it if any
        switch(error_no_newBlock)
        {
            case SUCCESS: break;
            case FSEEK_ERROR: cout << "newBlock: fseek error\n"; return -1;
            case FWRITE_ERROR: cout << "newBlock: fwrite error\n"; return -1;
            default: cout << "newBlock: unknown error\n"; return -1;
        }

        switch(error_no_writeBlock)
        {
            case SUCCESS: break;
            case FSEEK_ERROR: cout << "writeBlock: fseek error\n"; return -1;
            case FWRITE_ERROR: cout << "writeBlock: fwrite error\n"; return -1;
            default: cout << "writeBlock: unknown error\n"; return -1;
        }
        // check if there is more line in data.csv, if no more line, then exit from while(1) loop
    }

    int testBlock; int error_no_readBlock; Page* aPpage=new Page();
    cout<<"Input block number to check"; cin>>testBlock;
    if(error_no_readBlock=readBlock( testBlock, aPpage)==0) printPage(aPpage);
    else { cout<<"Block read error \n"; delete aPpage; return 0; }

    fclose(pCsvFile);
    fclose(pBinFile);
    delete aPpage;
    return 0;
}
