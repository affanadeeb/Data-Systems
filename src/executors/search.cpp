#include "global.h"
/**
 * @brief 
 * SYNTAX: res_table <- SEARCH FROM table_name WHERE column_name1 bin_op int_literal
 *              0     1     2    3      4       5       6            7       8
 */            
bool syntacticParseSEARCH()
{
    logger.log("syntacticParseSEARCH");
    if (tokenizedQuery.size() != 9 || tokenizedQuery[3] != "FROM" || tokenizedQuery[5] != "WHERE")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = SEARCH;
    parsedQuery.searchResultRelationName = tokenizedQuery[0];
    parsedQuery.searchRelationName = tokenizedQuery[4];
    parsedQuery.searchFirstColumnName = tokenizedQuery[6];

    string binaryOperator = tokenizedQuery[7];
    if (binaryOperator == "<")
        parsedQuery.searchBinaryOperator = LESS_THAN;
    else if (binaryOperator == ">")
        parsedQuery.searchBinaryOperator = GREATER_THAN;
    else if (binaryOperator == ">=" || binaryOperator == "=>")
        parsedQuery.searchBinaryOperator = GEQ;
    else if (binaryOperator == "<=" || binaryOperator == "=<")
        parsedQuery.searchBinaryOperator = LEQ;
    else if (binaryOperator == "==")
        parsedQuery.searchBinaryOperator = EQUAL;
    else if (binaryOperator == "!=")
        parsedQuery.searchBinaryOperator = NOT_EQUAL;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    regex numeric("[-]?[0-9]+");
    string secondArgument = tokenizedQuery[8];
    if (regex_match(secondArgument, numeric))
        parsedQuery.searchIntLiteral = stoi(secondArgument);
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }

    return true;
}

bool semanticParseSEARCH()
{
    logger.log("semanticParseSEARCH");

    if (tableCatalogue.isTable(parsedQuery.searchResultRelationName))
    {
        cout << "SEMANTIC ERROR: Resultant relation already exists" << endl;
        return false;
    }

    if (!tableCatalogue.isTable(parsedQuery.searchRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.searchFirstColumnName, parsedQuery.searchRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    return true;
}

void executeSEARCH()
{
    logger.log("executeSEARCH");
    Table* table=tableCatalogue.getTable(parsedQuery.searchRelationName);
    Table* sertable=new Table(parsedQuery.searchResultRelationName, table->columns); 
    int ind=table->getColumnIndex(parsedQuery.searchFirstColumnName);
    if (parsedQuery.searchBinaryOperator == LESS_THAN || 
        parsedQuery.searchBinaryOperator == LEQ || 
        parsedQuery.searchBinaryOperator == NOT_EQUAL) {
    
        auto [first, last] = table->bptree[ind]->searchLessThanRange(parsedQuery.searchIntLiteral);
        for (BPlusTreeNode* leaf = first; leaf != nullptr; leaf = leaf->next) {
            for (int i = 0; i < leaf->keys.size(); ++i) {
                if (leaf->keys[i] < parsedQuery.searchIntLiteral) {
                    int rowIndex = leaf->values[i];
                    Page pg = bufferManager.getPage(table->tableName, rowIndex / table->maxRowsPerBlock);
                    vector<int> row = pg.getRow(rowIndex % table->maxRowsPerBlock);
                    sertable->writeRow(row);
                } else {
                    break;
                }
            }
            if (leaf == last) break;
        }
    }
    
    if (parsedQuery.searchBinaryOperator == LEQ || 
        parsedQuery.searchBinaryOperator == GEQ || 
        parsedQuery.searchBinaryOperator == EQUAL) {
    
        auto [first, last] = table->bptree[ind]->searchkeyRange(parsedQuery.searchIntLiteral);
        for (BPlusTreeNode* leaf = first; leaf != nullptr; leaf = leaf->next) {
            for (int i = 0; i < leaf->keys.size(); ++i) {
                if (leaf->keys[i] == parsedQuery.searchIntLiteral) {
                    int rowIndex = leaf->values[i];
                    Page pg = bufferManager.getPage(table->tableName, rowIndex / table->maxRowsPerBlock);
                    vector<int> row = pg.getRow(rowIndex % table->maxRowsPerBlock);
                    sertable->writeRow(row);
                } else if (leaf->keys[i] > parsedQuery.searchIntLiteral) {
                    break;
                }
            }
            if (leaf == last) break;
        }
    }
    
    if (parsedQuery.searchBinaryOperator == GREATER_THAN || 
        parsedQuery.searchBinaryOperator == GEQ || 
        parsedQuery.searchBinaryOperator == NOT_EQUAL) {
    
        auto [first, last] = table->bptree[ind]->searchGreaterThanRange(parsedQuery.searchIntLiteral);
        for (BPlusTreeNode* leaf = first; leaf != nullptr; leaf = leaf->next) {
            for (int i = 0; i < leaf->keys.size(); ++i) {
                if (leaf->keys[i] > parsedQuery.searchIntLiteral) {
                    int rowIndex = leaf->values[i];
                    Page pg = bufferManager.getPage(table->tableName, rowIndex / table->maxRowsPerBlock);
                    vector<int> row = pg.getRow(rowIndex % table->maxRowsPerBlock);
                    sertable->writeRow(row);
                }
            }
            if (leaf == last) break;
        }
    }
    
    sertable->blockify();
    tableCatalogue.insertTable(sertable);
    cout<<sertable->columnCount<<"\n";
    for(int ind2=0;ind2<sertable->columnCount;ind2++){
        sertable->bptree.push_back(new BPlusTree(10));
                Cursor cursor=sertable->getCursor();
                vector<int> row;
                for (int rowCounter = 0; rowCounter < sertable->rowCount; rowCounter++)
                {
                    row = cursor.getNext();
                    sertable->bptree[ind2]->insertkey(row[ind2],rowCounter);
                }
        }
    cout<<"\n";
    cout << "Executing SEARCH" << endl;
    return;
}