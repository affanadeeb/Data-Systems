#include "global.h"
/**
 * @brief 
 * SYNTAX: UPDATE table_name WHERE column_name1 bin_op int_literal  SET col_name2 = value
 *            0         1     2         3          4       5         6     7      8    9
 */            
bool syntacticParseUPDATE()
{
    logger.log("syntacticParseUPDATE");
    if (tokenizedQuery.size() != 10 || tokenizedQuery[0] != "UPDATE" || tokenizedQuery[2] != "WHERE" || tokenizedQuery[6] != "SET" || tokenizedQuery[8] != "=")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = UPDATE;
    parsedQuery.updateRelationName = tokenizedQuery[1];
    parsedQuery.updateFirstColumnName = tokenizedQuery[3];
    parsedQuery.updateLastColumnName = tokenizedQuery[7];

    string binaryOperator = tokenizedQuery[4];
    if (binaryOperator == "<")
        parsedQuery.updateBinaryOperator = LESS_THAN;
    else if (binaryOperator == ">")
        parsedQuery.updateBinaryOperator = GREATER_THAN;
    else if (binaryOperator == ">=" || binaryOperator == "=>")
        parsedQuery.updateBinaryOperator = GEQ;
    else if (binaryOperator == "<=" || binaryOperator == "=<")
        parsedQuery.updateBinaryOperator = LEQ;
    else if (binaryOperator == "==")
        parsedQuery.updateBinaryOperator = EQUAL;
    else if (binaryOperator == "!=")
        parsedQuery.updateBinaryOperator = NOT_EQUAL;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    regex numeric("[-]?[0-9]+");
    string secondArgument = tokenizedQuery[5];
    if (regex_match(secondArgument, numeric))
        parsedQuery.updateIntLiteral = stoi(secondArgument);
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.updatevalue=stoi(tokenizedQuery[9]);
    return true;
}

bool semanticParseUPDATE()
{
    logger.log("semanticParseUPDATE");

    if (!tableCatalogue.isTable(parsedQuery.updateRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.updateFirstColumnName, parsedQuery.updateRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.updateLastColumnName, parsedQuery.updateRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    return true;
}

void executeUPDATE()
{
    logger.log("executeUPDATE");
    cout << "Executing UPDATE" << endl;
    Table* table=tableCatalogue.getTable(parsedQuery.updateRelationName);
    int ind=table->getColumnIndex(parsedQuery.updateFirstColumnName);
    int ind2=table->getColumnIndex(parsedQuery.updateLastColumnName);
    if (parsedQuery.updateBinaryOperator == LESS_THAN || 
        parsedQuery.updateBinaryOperator == LEQ || 
        parsedQuery.updateBinaryOperator == NOT_EQUAL) {
    
        auto [first, last] = table->bptree[ind]->searchLessThanRange(parsedQuery.updateIntLiteral);
        for (BPlusTreeNode* leaf = first; leaf != nullptr; leaf = leaf->next) {
            for (int i = 0; i < leaf->keys.size(); ++i) {
                if (leaf->keys[i] < parsedQuery.updateIntLiteral) {
                    int rowIndex = leaf->values[i];
                    Page pg = bufferManager.getPage(table->tableName, rowIndex / table->maxRowsPerBlock);
                    pg.setelement(rowIndex % table->maxRowsPerBlock, ind2, parsedQuery.updatevalue);
                    bufferManager.writePage(table->tableName, rowIndex / table->maxRowsPerBlock, pg.getRows(), pg.rowcountfn());
                    bufferManager.deletePage("../data/temp/" + table->tableName + "_Page" + to_string(rowIndex / table->maxRowsPerBlock));
                } else {
                    break;
                }
            }
            if (leaf == last) break;
        }
    }
    
    if (parsedQuery.updateBinaryOperator == LEQ || 
        parsedQuery.updateBinaryOperator == GEQ || 
        parsedQuery.updateBinaryOperator == EQUAL) {
    
        auto [first, last] = table->bptree[ind]->searchkeyRange(parsedQuery.updateIntLiteral);
        for (BPlusTreeNode* leaf = first; leaf != nullptr; leaf = leaf->next) {
            for (int i = 0; i < leaf->keys.size(); ++i) {
                if (leaf->keys[i] == parsedQuery.updateIntLiteral) {
                    int rowIndex = leaf->values[i];
                    Page pg = bufferManager.getPage(table->tableName, rowIndex / table->maxRowsPerBlock);
                    pg.setelement(rowIndex % table->maxRowsPerBlock, ind2, parsedQuery.updatevalue);
                    bufferManager.writePage(table->tableName, rowIndex / table->maxRowsPerBlock, pg.getRows(), pg.rowcountfn());
                    bufferManager.deletePage("../data/temp/" + table->tableName + "_Page" + to_string(rowIndex / table->maxRowsPerBlock));
                } else if (leaf->keys[i] > parsedQuery.updateIntLiteral) {
                    break;
                }
            }
            if (leaf == last) break;
        }
    }
    
    if (parsedQuery.updateBinaryOperator == GREATER_THAN || 
        parsedQuery.updateBinaryOperator == GEQ || 
        parsedQuery.updateBinaryOperator == NOT_EQUAL) {
    
        auto [first, last] = table->bptree[ind]->searchGreaterThanRange(parsedQuery.updateIntLiteral);
        for (BPlusTreeNode* leaf = first; leaf != nullptr; leaf = leaf->next) {
            for (int i = 0; i < leaf->keys.size(); ++i) {
                if (leaf->keys[i] > parsedQuery.updateIntLiteral) {
                    int rowIndex = leaf->values[i];
                    Page pg = bufferManager.getPage(table->tableName, rowIndex / table->maxRowsPerBlock);
                    pg.setelement(rowIndex % table->maxRowsPerBlock, ind2, parsedQuery.updatevalue);
                    bufferManager.writePage(table->tableName, rowIndex / table->maxRowsPerBlock, pg.getRows(), pg.rowcountfn());
                    bufferManager.deletePage("../data/temp/" + table->tableName + "_Page" + to_string(rowIndex / table->maxRowsPerBlock));
                }
            }
            if (leaf == last) break;
        }
    }
    
    table->bptree[ind2]->clear();
            Cursor cursor=table->getCursor();
            vector<int> row;
            for (int rowCounter = 0; rowCounter < table->rowCount; rowCounter++)
            {
                row = cursor.getNext();
                table->bptree[ind2]->insertkey(row[ind2],rowCounter);
            }
    return;
}