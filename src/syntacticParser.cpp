#include "global.h"

bool syntacticParse()
{
    logger.log("syntacticParse");
    string possibleQueryType = tokenizedQuery[0];

    if (tokenizedQuery.size() < 2)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }

    if (possibleQueryType == "CLEAR")
        return syntacticParseCLEAR();
    else if (possibleQueryType == "INDEX")
        return syntacticParseINDEX();
    else if (possibleQueryType == "LIST")
        return syntacticParseLIST();
    else if (possibleQueryType == "LOAD")
        return syntacticParseLOAD();
    else if (possibleQueryType == "PRINT")
        return syntacticParsePRINT();
    else if (possibleQueryType == "RENAME")
        return syntacticParseRENAME();
    else if(possibleQueryType == "EXPORT")
        return syntacticParseEXPORT();
    else if(possibleQueryType == "ROTATE")
        return syntacticParseROTATE();
    else if(possibleQueryType == "CROSSTRANSPOSE")
        return syntacticParseCROSSTRANSPOSE();
    else if(possibleQueryType == "CHECKANTISYM")
        return syntacticParseCHECKANTISYM();
    else if(possibleQueryType == "SOURCE")
        return syntacticParseSOURCE();
    else if (possibleQueryType == "SORT")
        return syntacticParseSORT();
    else if (possibleQueryType == "INSERT")
        return syntacticParseINSERT();
    else if (possibleQueryType == "UPDATE")
        return syntacticParseUPDATE();
    else if (possibleQueryType == "DELETE")
        return syntacticParseDELETE();
    else
    {
        string resultantRelationName = possibleQueryType;
        if (tokenizedQuery[1] != "<-" || tokenizedQuery.size() < 3)
        {
            cout << "SYNTAX ERROR" << endl;
            return false;
        }
        possibleQueryType = tokenizedQuery[2];
        if (possibleQueryType == "PROJECT")
            return syntacticParsePROJECTION();
        else if (possibleQueryType == "SELECT")
            return syntacticParseSELECTION();
        else if (possibleQueryType == "JOIN")
            return syntacticParseJOIN();
        else if (possibleQueryType == "CROSS")
            return syntacticParseCROSS();
        else if (possibleQueryType == "DISTINCT")
            return syntacticParseDISTINCT();
        else if (possibleQueryType == "ORDER")
            return syntacticParseORDER();
        else if (possibleQueryType == "GROUP")
            return syntacticParseGROUP();
        else if (possibleQueryType == "SEARCH")
            return syntacticParseSEARCH();
        {
            cout << "SYNTAX ERROR" << endl;
            return false;
        }
    }
    return false;
}

ParsedQuery::ParsedQuery()
{
}

void ParsedQuery::clear()
{
    logger.log("ParseQuery::clear");
    this->queryType = UNDETERMINED;

    this->clearRelationName = "";

    this->crossResultRelationName = "";
    this->crossFirstRelationName = "";
    this->crossSecondRelationName = "";

    this->distinctResultRelationName = "";
    this->distinctRelationName = "";

    this->exportRelationName = "";

    this->indexingStrategy = NOTHING;
    this->indexColumnName = "";
    this->indexRelationName = "";

    this->joinBinaryOperator = NO_BINOP_CLAUSE;
    this->joinResultRelationName = "";
    this->joinFirstRelationName = "";
    this->joinSecondRelationName = "";
    this->joinFirstColumnName = "";
    this->joinSecondColumnName = "";

    this->loadRelationName = "";

    this->printRelationName = "";

    this->projectionResultRelationName = "";
    this->projectionColumnList.clear();
    this->projectionRelationName = "";

    this->renameFromColumnName = "";
    this->renameToColumnName = "";
    this->renameRelationName = "";

    this->selectType = NO_SELECT_CLAUSE;
    this->selectionBinaryOperator = NO_BINOP_CLAUSE;
    this->selectionResultRelationName = "";
    this->selectionRelationName = "";
    this->selectionFirstColumnName = "";
    this->selectionSecondColumnName = "";
    this->selectionIntLiteral = 0;

    this->sortingStrategy = NO_SORT_CLAUSE;
    this->sortResultRelationName = "";
    this->sortColumnName = "";
    this->sortRelationName = "";
    this->sortColumns.clear();
    this->sortStrategy.clear();

    this->orderResultRelationName = "";
    this->orderColumnName = "";
    this->orderRelationName = "";

    this->groupResultRelationName = "";
    this->groupRelationName = "";
    this->groupColumn1Name = "";
    this->groupColumn2Name = "";
    this->groupColumn3Name = "";
    this->groupBinaryOperator = NO_BINOP_CLAUSE;
    this->groupAggregateType1 = NO_AGGREGATE_CLAUSE;
    this->groupAggregateType2 = NO_AGGREGATE_CLAUSE;

    this->searchBinaryOperator = NO_BINOP_CLAUSE;
    this->searchResultRelationName = "";
    this->searchRelationName = "";
    this->searchFirstColumnName = "";
    this->searchIntLiteral = 0;

    this->updateBinaryOperator = NO_BINOP_CLAUSE;
    this->updateFirstColumnName = "";
    this->updateLastColumnName = "";
    this->updateRelationName = "";
    this->updateIntLiteral = 0;
    this->updatevalue = 0;

    this->deleteBinaryOperator = NO_BINOP_CLAUSE;
    this->deleteFirstColumnName = "";
    this->deleteRelationName = "";
    this->deleteIntLiteral = 0;

    this->insertRelationName = "";
    this->insertColumnNames.clear();
    this->insertValues.clear();

    this->sourceFileName = "";
}

/**
 * @brief Checks to see if source file exists. Called when LOAD command is
 * invoked.
 *
 * @param tableName 
 * @return true 
 * @return false 
 */
bool isFileExists(string tableName)
{
    string fileName = "../data/" + tableName + ".csv";
    struct stat buffer;
    return (stat(fileName.c_str(), &buffer) == 0);
}

/**
 * @brief Checks to see if source file exists. Called when SOURCE command is
 * invoked.
 *
 * @param tableName 
 * @return true 
 * @return false 
 */
bool isQueryFile(string fileName){
    fileName = "../data/" + fileName + ".ra";
    struct stat buffer;
    return (stat(fileName.c_str(), &buffer) == 0);
}
