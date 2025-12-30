#include "global.h"


bool syntacticParseCROSSTRANSPOSE()
{
    tabormat=1;
    logger.log("syntacticParseCHECKANTISYM");
    if (tokenizedQuery.size() != 3)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = CROSSTRANSPOSE;
    parsedQuery.crossFirstRelationName = tokenizedQuery[1];
    parsedQuery.crossSecondRelationName = tokenizedQuery[2];
    return true;
}

bool semanticParseCROSSTRANSPOSE()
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

void executeCROSSTRANSPOSE(){
    Matrix matrix1 = *(matrixCatalogue.getMatrix(parsedQuery.crossFirstRelationName));
    Matrix matrix2 = *(matrixCatalogue.getMatrix(parsedQuery.crossSecondRelationName));
    Page page1;
    Page page2;
    int z1=matrix1.rowCount;
    int z2=matrix2.rowCount;
    Cursor cursor1 = matrix1.getCursor();
    vector<int> row1;
    vector<int> row2;
    vector<int> row3;
    vector<int> row4;
    for(int i=0;i<z1;i++){
        Cursor cursor2 = matrix2.getCursor();
        for(int j=0;j<z2;j++){
            row2=cursor2.getNext();
            row3.push_back(row2[i]);
        }
    }

    return;
}