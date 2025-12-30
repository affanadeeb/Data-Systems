#include "global.h"
/**
 * @brief 
 * SYNTAX: LOAD relation_name
 */
bool syntacticParseLOAD()
{
    logger.log("syntacticParseLOAD");
    if (tokenizedQuery.size() < 2 || tokenizedQuery.size() > 3)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    else if(tokenizedQuery[1]=="MATRIX" &&  tokenizedQuery.size()!=3){
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    else if(tokenizedQuery[1]!="MATRIX" && tokenizedQuery.size()!=2){
        cout << "SYNTAX ERROR" << endl;
        return false;
    }

    parsedQuery.queryType = LOAD;
    if(tokenizedQuery[1]=="MATRIX"){
        parsedQuery.loadRelationName = tokenizedQuery[2];
    return true;
    }
    parsedQuery.loadRelationName = tokenizedQuery[1];
    return true;
}

bool semanticParseLOAD()
{
    logger.log("semanticParseLOAD");
    if (tokenizedQuery[1]=="MATRIX" && matrixCatalogue.isMatrix(parsedQuery.loadRelationName))
    {
        cout << "SEMANTIC ERROR: Matrix already exists" << endl;
        return false;
    }
    if (tokenizedQuery[1]!="MATRIX" && tableCatalogue.isTable(parsedQuery.loadRelationName))
    {
        cout << "SEMANTIC ERROR: Relation already exists" << endl;
        return false;
    }

    if (!isFileExists(parsedQuery.loadRelationName))
    {
        cout << "SEMANTIC ERROR: Data file doesn't exist" << endl;
        return false;
    }
    return true;
}

void executeLOAD()
{
    if(tokenizedQuery[1]=="MATRIX"){
        Matrix *matrix = new Matrix(parsedQuery.loadRelationName);
    if (matrix->load())
    {
        matrixCatalogue.insertMatrix(matrix);
        cout << "Loaded Table. Column Count: " << matrix->columnCount << " Row Count: " << matrix->rowCount << endl;
    }
    return ;
    }
    logger.log("executeLOAD");

    Table *table = new Table(parsedQuery.loadRelationName);
    
    if (table->load())
    {
        tableCatalogue.insertTable(table);
        cout << "Loaded Table. Column Count: " << table->columnCount << " Row Count: " << table->rowCount << endl;
        for(int i=0;i<table->columnCount;i++){
            table->bptree.push_back(new BPlusTree((BLOCK_SIZE * 1000) / (sizeof(int) * 2)));
            Cursor cursor=table->getCursor();
            vector<int> row;
            for (int rowCounter = 0; rowCounter < table->rowCount; rowCounter++)
            {
                row = cursor.getNext();
                table->bptree[i]->insertkey(row[i],rowCounter);
            }
            
        }

    }
    table->bptree[0]->printTree();

    return;
}
