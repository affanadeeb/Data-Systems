#include "global.h"

bool syntacticParseCHECKANTISYM()
{
    tabormat=1;
    logger.log("syntacticParseCHECKANTISYM");
    if (tokenizedQuery.size() != 3)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = CHECKANTISYM;
    parsedQuery.crossFirstRelationName = tokenizedQuery[1];
    parsedQuery.crossSecondRelationName = tokenizedQuery[2];
    return true;
}

bool semanticParseCHECKANTISYM()
{
    logger.log("semanticParseCROSS");
    //Both tables must exist and resultant table shouldn't

    if (!matrixCatalogue.isMatrix(parsedQuery.crossFirstRelationName) || !matrixCatalogue.isMatrix(parsedQuery.crossSecondRelationName))
    {
        cout << "SEMANTIC ERROR: Atleast one Matrix don't exist" << endl;
        return false;
    }
    return true;
}

void executeCHECKANTISYM(){
    Matrix matrix1 = *(matrixCatalogue.getMatrix(parsedQuery.crossFirstRelationName));
    Matrix matrix2 = *(matrixCatalogue.getMatrix(parsedQuery.crossSecondRelationName));
    if(matrix1.rowCount!=matrix2.rowCount){
        cout<<"FALSE\n";
        return;
    }
    int z=matrix1.rowCount;
    Cursor cursor1 = matrix1.getCursor();
    vector<int> row1;
    vector<int> row2;
    int flag=0;
    for(int i=0;i<z;i++){
        row1=cursor1.getNext();
        Cursor cursor2 = matrix2.getCursor();
        for(int j=0;j<z;j++){
            row2=cursor2.getNext();
            if(row1[j]!=-row2[i]){flag=1;break;}
        }
        if(flag==1){break;}
    }
    if(flag==0){cout<<"TRUE\n";}
    else{cout<<"FALSE"<<"\n";}
    return;
}