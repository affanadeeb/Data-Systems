#include "global.h"
/**
 * @brief 
 * SYNTAX: DELETE FROM table_name WHERE column_name1 bin_op int_literal
 *            0     1     2         3          4        5       6 
 */            
bool syntacticParseDELETE()
{
    logger.log("syntacticParseDELETE");
    if (tokenizedQuery.size() != 7 || tokenizedQuery[0] != "DELETE" || tokenizedQuery[1] != "FROM" || tokenizedQuery[3] != "WHERE")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = DELETE;
    parsedQuery.deleteRelationName = tokenizedQuery[2];
    parsedQuery.deleteFirstColumnName = tokenizedQuery[4];

    string binaryOperator = tokenizedQuery[5];
    if (binaryOperator == "<")
        parsedQuery.deleteBinaryOperator = LESS_THAN;
    else if (binaryOperator == ">")
        parsedQuery.deleteBinaryOperator = GREATER_THAN;
    else if (binaryOperator == ">=" || binaryOperator == "=>")
        parsedQuery.deleteBinaryOperator = GEQ;
    else if (binaryOperator == "<=" || binaryOperator == "=<")
        parsedQuery.deleteBinaryOperator = LEQ;
    else if (binaryOperator == "==")
        parsedQuery.deleteBinaryOperator = EQUAL;
    else if (binaryOperator == "!=")
        parsedQuery.deleteBinaryOperator = NOT_EQUAL;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    regex numeric("[-]?[0-9]+");
    string secondArgument = tokenizedQuery[6];
    if (regex_match(secondArgument, numeric))
        parsedQuery.deleteIntLiteral = stoi(secondArgument);
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }

    return true;
}

bool semanticParseDELETE()
{
    logger.log("semanticParseDELETE");

    if (!tableCatalogue.isTable(parsedQuery.deleteRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.deleteFirstColumnName, parsedQuery.deleteRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    return true;
}

void executeDELETE()
{
    logger.log("executeDELETE");
    Table* table=tableCatalogue.getTable(parsedQuery.deleteRelationName);
    int ind=table->getColumnIndex(parsedQuery.deleteFirstColumnName);
    vector<int> result;
    Cursor cursor1(table->tableName,0);
    int u=0;
    for(int i=0;i<table->rowCount;i++){
        Page pg=bufferManager.getPage(table->tableName,u/table->maxRowsPerBlock);
        vector<int> row=cursor1.getNext();
        if((parsedQuery.deleteBinaryOperator==LESS_THAN && row[ind]<parsedQuery.deleteIntLiteral)||
        (parsedQuery.deleteBinaryOperator==GREATER_THAN && row[ind]>parsedQuery.deleteIntLiteral)||
        (parsedQuery.deleteBinaryOperator==LEQ && row[ind]<=parsedQuery.deleteIntLiteral)||
        (parsedQuery.deleteBinaryOperator==GEQ && row[ind]>=parsedQuery.deleteIntLiteral)||
        (parsedQuery.deleteBinaryOperator==EQUAL && row[ind]==parsedQuery.deleteIntLiteral)||
        (parsedQuery.deleteBinaryOperator==NOT_EQUAL && row[ind]!=parsedQuery.deleteIntLiteral)){

        }
        else{
            pg.setrow(u%table->maxRowsPerBlock,row);
            bufferManager.writePage(table->tableName,(u)/table->maxRowsPerBlock,pg.getRows(),pg.rowcountfn());
            bufferManager.deletePage("../data/temp/"+table->tableName + "_Page" + to_string(u/table->maxRowsPerBlock));
            u+=1;
        }
        
    }
    int u1=0;
    while(u<table->rowCount){
        Page pg=bufferManager.getPage(table->tableName,u/table->maxRowsPerBlock);
        vector<int> row(table->columnCount,0);
            pg.deleteRow(row);
            table->rowsPerBlockCount[u/table->maxRowsPerBlock]-=1;
            bufferManager.writePage(table->tableName,(u)/table->maxRowsPerBlock,pg.getRows(),pg.rowcountfn());
            bufferManager.deletePage("../data/temp/"+table->tableName + "_Page" + to_string(u/table->maxRowsPerBlock));
            u+=1;
            u1+=1;
    }
    int z=table->blockCount-1;
    while(table->rowsPerBlockCount[z]==0){
        bufferManager.deletePage("../data/temp/"+table->tableName + "_Page" + to_string(z));
        bufferManager.deleteFile("../data/temp/"+table->tableName + "_Page" + to_string(z));
        z-=1;
        table->blockCount--;
        table->rowsPerBlockCount.pop_back();
    }
    table->rowCount-=u1;
    for(int ind2=0;ind2<table->columnCount;ind2++){
    table->bptree[ind2]->clear();
            Cursor cursor=table->getCursor();
            vector<int> row;
            for (int rowCounter = 0; rowCounter < table->rowCount; rowCounter++)
            {
                row = cursor.getNext();
                table->bptree[ind2]->insertkey(row[ind2],rowCounter);
            }
    }
    cout << "Executing DELETE" << endl;
    return;
}