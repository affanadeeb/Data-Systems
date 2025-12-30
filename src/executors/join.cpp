#include "global.h"
/**
 * @brief 
 * SYNTAX: R <- JOIN relation_name1, relation_name2 ON column_name1 bin_op column_name2
 */
bool syntacticParseJOIN()
{
    logger.log("syntacticParseJOIN");
    if (tokenizedQuery.size() != 8 || tokenizedQuery[5] != "ON")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = JOIN;
    parsedQuery.joinResultRelationName = tokenizedQuery[0];
    parsedQuery.joinFirstRelationName = tokenizedQuery[3];
    parsedQuery.joinSecondRelationName = tokenizedQuery[4];
    parsedQuery.joinFirstColumnName = tokenizedQuery[6];
    parsedQuery.joinSecondColumnName = tokenizedQuery[7];

    // if (binaryOperator == "<")
    //     parsedQuery.joinBinaryOperator = LESS_THAN;
    // else if (binaryOperator == ">")
    //     parsedQuery.joinBinaryOperator = GREATER_THAN;
    // else if (binaryOperator == ">=" || binaryOperator == "=>")
    //     parsedQuery.joinBinaryOperator = GEQ;
    // else if (binaryOperator == "<=" || binaryOperator == "=<")
    //     parsedQuery.joinBinaryOperator = LEQ;
    // else if (binaryOperator == "==")
    //     parsedQuery.joinBinaryOperator = EQUAL;
    // else if (binaryOperator == "!=")
    //     parsedQuery.joinBinaryOperator = NOT_EQUAL;
    // else
    // {
    //     cout << "SYNTAX ERROR" << endl;
    //     return false;
    // }
    parsedQuery.joinBinaryOperator = EQUAL;
    return true;
}

bool semanticParseJOIN()
{
    logger.log("semanticParseJOIN");

    if (tableCatalogue.isTable(parsedQuery.joinResultRelationName))
    {
        cout << "SEMANTIC ERROR: Resultant relation already exists" << endl;
        return false;
    }

    if (!tableCatalogue.isTable(parsedQuery.joinFirstRelationName) || !tableCatalogue.isTable(parsedQuery.joinSecondRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.joinFirstColumnName, parsedQuery.joinFirstRelationName) || !tableCatalogue.isColumnFromTable(parsedQuery.joinSecondColumnName, parsedQuery.joinSecondRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }
    return true;
}

void executeJOIN()
{
    logger.log("executeJOIN");

    Table* table1 = tableCatalogue.getTable(parsedQuery.joinFirstRelationName);
    Table* table2 = tableCatalogue.getTable(parsedQuery.joinSecondRelationName);

    bool isTable1Smaller = table1->rowCount <= table2->rowCount;

    int smallerTableIndex = isTable1Smaller ? table1->getColumnIndex(parsedQuery.joinFirstColumnName)
                                            : table2->getColumnIndex(parsedQuery.joinSecondColumnName);
    int largerTableIndex = isTable1Smaller ? table2->getColumnIndex(parsedQuery.joinSecondColumnName)
                                           : table1->getColumnIndex(parsedQuery.joinFirstColumnName);

    int mxrws=isTable1Smaller ? table1->maxRowsPerBlock
                    : table2->maxRowsPerBlock;                                         
    vector<string> rescol;
        rescol.insert(rescol.end(), table1->columns.begin(), table1->columns.end());
        rescol.insert(rescol.end(), table2->columns.begin(), table2->columns.end());
    
    Table* restable = new Table(parsedQuery.joinResultRelationName, rescol);
    int K=9;
    int pg;
    if(isTable1Smaller){
        pg=ceil((double)table1->rowCount/(double)table1->maxRowsPerBlock);
    }
    else{
        pg=ceil((double)table2->rowCount/(double)table2->maxRowsPerBlock);
    }
    for(int i1=0;i1<pg;i1+=K){
    unordered_map<int, vector<vector<int>>> hashTable;
    Cursor smallerCursor = isTable1Smaller ? Cursor(table1->tableName,i1) : Cursor(table2->tableName,i1);
    vector<int> smallerRow = smallerCursor.getNext();
    int u1=0;
    while (!smallerRow.empty())
    {   if(u1==K*mxrws){
        break;
        }
        int hashKey = smallerRow[smallerTableIndex];
        hashTable[hashKey%7].push_back(smallerRow);
        smallerRow = smallerCursor.getNext();
        u1+=1;
    }
    parsedQuery.orderResultRelationName = "TEMPORARY";
    if(isTable1Smaller){
    parsedQuery.orderRelationName = parsedQuery.joinSecondRelationName;
    parsedQuery.orderColumnName = parsedQuery.joinSecondColumnName;;
    }
    else{
        parsedQuery.orderRelationName = parsedQuery.joinFirstRelationName;
        parsedQuery.orderColumnName = parsedQuery.joinFirstColumnName;;
    }
    parsedQuery.sortingStrategy = ASC;
    executeORDER();
    Table* table3=tableCatalogue.getTable("TEMPORARY");
    Cursor largerCursor = table3->getCursor();
    vector<int> largerRow = largerCursor.getNext();
    vector<int> resrow;
    resrow.reserve(restable->columnCount);

    while (!largerRow.empty())
    {
        int hashKey = largerRow[largerTableIndex]%7;
        if (hashTable.find(hashKey) != hashTable.end())
        {
            for (const auto& matchingRow : hashTable[hashKey])
            {   if(largerRow[largerTableIndex]==matchingRow[smallerTableIndex]){
                if(isTable1Smaller){
                    resrow = matchingRow;
                    resrow.insert(resrow.end(), largerRow.begin(), largerRow.end());
                }
                else{
                    resrow = largerRow;
                    resrow.insert(resrow.end(), matchingRow.begin(), matchingRow.end());
                }
                restable->writeRow<int>(resrow);
            }
            }
        }
        largerRow = largerCursor.getNext();
    }
    tableCatalogue.deleteTable("TEMPORARY");
}
    restable->blockify();
    tableCatalogue.insertTable(restable);
    parsedQuery.sortRelationName=restable->tableName;
    parsedQuery.sortStrategy.push_back(ASC);
    if(isTable1Smaller){
    parsedQuery.sortColumns.push_back(restable->columns[smallerTableIndex]);
    }
    else{
        parsedQuery.sortColumns.push_back(restable->columns[largerTableIndex]);
    }
    executeSORT();
    return;
}