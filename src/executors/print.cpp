#include "global.h"
/**
 * @brief 
 * SYNTAX: PRINT relation_name
 */
bool syntacticParsePRINT()
{
    logger.log("syntacticParsePRINT");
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
    parsedQuery.queryType = PRINT;
    if(tokenizedQuery[1]=="MATRIX"){
        parsedQuery.printRelationName = tokenizedQuery[2];
    return true;
    }
    parsedQuery.printRelationName = tokenizedQuery[1];
    return true;
}

bool semanticParsePRINT()
{
    logger.log("semanticParsePRINT");
    if (tokenizedQuery[1]=="MATRIX" && !matrixCatalogue.isMatrix(parsedQuery.printRelationName))
    {
        cout << "SEMANTIC ERROR: Matrix doesn't exists" << endl;
        return false;
    }
    if (tokenizedQuery[1]!="MATRIX" && !tableCatalogue.isTable(parsedQuery.printRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exists" << endl;
        return false;
    }
    return true;
}

void executePRINT()
{   if(tokenizedQuery[1]=="MATRIX"){
    Matrix* table = matrixCatalogue.getMatrix(parsedQuery.printRelationName);
    table->print();
    return ;
    }
    logger.log("executePRINT");
    Table* table = tableCatalogue.getTable(parsedQuery.printRelationName);
    table->print();
    return;
}
