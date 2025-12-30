#include "global.h"

/**
 * @brief 
 * SYNTAX: ROTATE <relation_name> 
 */

bool syntacticParseROTATE()
{ tabormat=1;
    logger.log("syntacticParseROTATE");

    if ( tokenizedQuery.size() != 2)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }

    parsedQuery.queryType = ROTATE;
    parsedQuery.exportRelationName = tokenizedQuery[1];
    return true;
}

bool semanticParseROTATE()
{
    logger.log("semanticParseROTATE");
    //Table should exist
    if (matrixCatalogue.isMatrix(parsedQuery.exportRelationName))
        return true;
    cout << "SEMANTIC ERROR: No such relation exists" << endl;
    return false;
}

void executeROTATE()
{   
if(tabormat==1){
    Matrix matrix1 = *(matrixCatalogue.getMatrix(parsedQuery.exportRelationName));
    Matrix matrix2 = *(matrixCatalogue.getMatrix(parsedQuery.exportRelationName));
    Matrix matrix3 = *(matrixCatalogue.getMatrix(parsedQuery.exportRelationName));
    Matrix matrix4 = *(matrixCatalogue.getMatrix(parsedQuery.exportRelationName));
    int maxi = matrix1.maxRowsPerBlock;
    cout<<maxi<<"\n";
//     Page page1;
//     Page page2;
    
//    table->rotate();
//     logger.log("executeROTATE");
    // Cursor cursor2 = matrix2.getCursor();
    // Cursor cursor3 = matrix3.getCursor();
    // Cursor cursor4 = matrix4.getCursor();
    vector<int> row1;
    int n=matrix1.rowCount;
    vector<vector<int>> frows(n, vector<int>(n));
    Cursor cursor0=matrix1.getCursor();
    for(int i=0;i<n;i++){
        vector<int> rowi=cursor0.getNext();
    }
    for(int i=0;i<n/2;i++){
        for(int j=i;j<n-i-1;j++){
                int r1=i%maxi;
                int r2=j%maxi;
                int r3=(n-1-i)%maxi;
                int r4=(n-1-j)%maxi;
                Page page1=bufferManager.getPage(matrix1.tableName,i/maxi);
                Page page2=bufferManager.getPage(matrix1.tableName,j/maxi);
                Page page3=bufferManager.getPage(matrix1.tableName,(n-1-i)/maxi);
                Page page4=bufferManager.getPage(matrix1.tableName,(n-1-j)/maxi);
                vector<int> v1=page1.getRow(r1);
                vector<int> v2=page2.getRow(r2);
                vector<int> v3=page3.getRow(r3);
                vector<int> v4=page4.getRow(r4);
                int z=v1[j];
                v1[j]=v4[i];
                v4[i]=v3[n-1-j];
                v3[n-1-j]=v2[n-1-i];
                v2[n-1-i]=z; 
                page1.setelement(r1,j,v1[j]);
                bufferManager.writePage(matrix1.tableName,i/maxi,page1.getRows(),page1.rowcountfn());
                bufferManager.deletePage("../data/temp/"+matrix1.tableName + "_Page" + to_string(i/maxi));
                page2=bufferManager.getPage(matrix1.tableName,j/maxi);
                page2.setelement(r2,n-1-i,v2[j]);
                bufferManager.writePage(matrix1.tableName,j/maxi,page2.getRows(),page2.rowcountfn());
                bufferManager.deletePage("../data/temp/"+matrix1.tableName + "_Page" + to_string(j/maxi));
                page3=bufferManager.getPage(matrix1.tableName,(n-1-i)/maxi);
                page3.setelement(r3,n-1-j,v3[n-1-j]);
                bufferManager.writePage(matrix1.tableName,(n-1-i)/maxi,page3.getRows(),page3.rowcountfn());
                bufferManager.deletePage("../data/temp/"+matrix1.tableName + "_Page" + to_string((n-1-i)/maxi));
                page4=bufferManager.getPage(matrix1.tableName,(n-1-j)/maxi);
                page4.setelement(r4,i,v4[i]);
                bufferManager.writePage(matrix1.tableName,(n-1-j)/maxi,page4.getRows(),page4.rowcountfn());
                bufferManager.deletePage("../data/temp/"+matrix1.tableName + "_Page" + to_string((n-1-j)/maxi));
        }
    }

    return;
}

}
