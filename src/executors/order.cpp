#include"global.h"
/**
 * @brief File contains method to process ORDER BY commands.
 * 
 * syntax:
 * R <- ORDER BY attribute_name ASC|DESC ON table_name
 * 
 * sorting_order = ASC | DESC 
 */
bool syntacticParseORDER(){
    logger.log("syntacticParseORDER");
    if(tokenizedQuery.size()!= 8 || tokenizedQuery[3] != "BY" || tokenizedQuery[6] != "ON"){
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    parsedQuery.queryType = ORDER;
    parsedQuery.orderResultRelationName = tokenizedQuery[0];
    parsedQuery.orderRelationName = tokenizedQuery[7];
    parsedQuery.orderColumnName = tokenizedQuery[4];
    string sortingStrategy = tokenizedQuery[5];
    if(sortingStrategy == "ASC")
        parsedQuery.sortingStrategy = ASC;
    else if(sortingStrategy == "DESC")
        parsedQuery.sortingStrategy = DESC;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    return true;
}

bool semanticParseORDER(){
    logger.log("semanticParseORDER");

    if(tableCatalogue.isTable(parsedQuery.orderResultRelationName)){
        cout<<"SEMANTIC ERROR: Resultant relation already exists"<<endl;
        return false;
    }

    if(!tableCatalogue.isTable(parsedQuery.orderRelationName)){
        cout<<"SEMANTIC ERROR: Relation doesn't exist"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.orderColumnName, parsedQuery.orderRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    return true;
}
int colinds;
static bool orderComparator(vector<int> a, vector<int> b) {
            if (parsedQuery.sortingStrategy==ASC){
                return a[colinds] < b[colinds];}
            else if (parsedQuery.sortingStrategy==DESC){
                return a[colinds] > b[colinds];}
}
struct OrderComparator1 {
    bool operator()(const pair<vector<int>,int>& a, const pair<vector<int>,int>& b) const {
        if (parsedQuery.sortingStrategy == ASC) {
            return a.first[colinds] > b.first[colinds];  // Min-heap for ASC
        } else {
            return a.first[colinds] < b.first[colinds];  // Max-heap for DESC
        }
    }
};
void executeORDER(){
    logger.log("executeORDER");
    Table* table = tableCatalogue.getTable(parsedQuery.orderRelationName);
    Table *sortedTable = new Table(parsedQuery.orderResultRelationName, table->columns); 
    Cursor cursor = table->getCursor();
    vector<int> row = cursor.getNext();
    while (!row.empty()) {
        sortedTable->writeRow(row);
        row = cursor.getNext();
    }
    sortedTable->blockify();
    tableCatalogue.insertTable(sortedTable);
    colinds=sortedTable->getColumnIndex(parsedQuery.orderColumnName);
    int count=0;
    Cursor cursor1=sortedTable->getCursor();
    int ind=0;
    vector<vector<int>> v;
    int pg=0;
    while(true){
        vector<int> row1=cursor1.getNext();
        if(row1.empty()){
            break;
        }
        count++;
        v.push_back(row1);
        if(count==sortedTable->maxRowsPerBlock){
            sort(v.begin(),v.end(),orderComparator);
            bufferManager.writePage(sortedTable->tableName, pg, v, count);
            bufferManager.deletePage("../data/temp/"+sortedTable->tableName + "_Page" + to_string(pg));
            v.clear();
            count=0;
            pg+=1;
        }
    }
    if (v.size() > 0) {
        sort(v.begin(), v.end(), orderComparator);
        bufferManager.writePage(sortedTable->tableName, pg, v, count);
        bufferManager.deletePage("../data/temp/"+sortedTable->tableName + "_Page" + to_string(pg));
        count = 0;
        v.clear();
        pg+=1;
    }


    int mergiters = ceil(log((int)sortedTable->blockCount) / log(9));
    // // K-way merge




    int K = 9;
    for(int i1=1;i1<=mergiters;i1++){
    count=0;
    int pg1=0;
    int sz=pow(K,i1);
    int nsz=sz/K;

    for(int i2=0;i2<pg;i2+=sz){
    vector<Cursor> pageCursor;
    map<int,int> arr;
    for(int i=i2;i<min(i2+sz,pg);i+=nsz){
        pageCursor.push_back(Cursor(sortedTable->tableName,i));
        arr[i]=0;
    }
    priority_queue<pair<vector<int>,int>,vector<pair<vector<int>,int>>,OrderComparator1> pq;
    vector<vector<int>> v1;
    for(int i=0;i<pageCursor.size();i++){
        pq.push({pageCursor[i].getNext(),i});
    }
    while(!pq.empty()){
        pair<vector<int>,int> pp=pq.top();
        pq.pop();
        arr[pp.second]+=1;
        v1.push_back(pp.first);
        count++;
        if(count==sortedTable->maxRowsPerBlock){
            ofstream fout("../data/temp/"+sortedTable->tableName+"_Temporary_"+to_string(pg1), ios::trunc);
            for (int rowCounter = 0; rowCounter < v1.size(); rowCounter++)
            {
                for (int columnCounter = 0; columnCounter < v1[rowCounter].size(); columnCounter++)
                {   if (columnCounter != 0)
                        fout << " ";
                    fout << v1[rowCounter][columnCounter];
                }
                fout << endl;
            }
            fout.close();
            count=0;
            pg1+=1;
            v1.clear();
        }


        if(arr[pp.second]!=(nsz)*sortedTable->maxRowsPerBlock){
            vector<int> row1=pageCursor[pp.second].getNext();
            if(!row1.empty()){
            pq.push({row1,pp.second});}
        }
    }
    if(v1.size()>0){
    ofstream fout("../data/temp/"+sortedTable->tableName+"_Temporary_"+to_string(pg1), ios::trunc);
            for (int rowCounter = 0; rowCounter < v1.size(); rowCounter++)
            {
                for (int columnCounter = 0; columnCounter < v1[rowCounter].size(); columnCounter++)
                {   if (columnCounter != 0)
                        fout << " ";
                    fout << v1[rowCounter][columnCounter];
                }
                fout << endl;
            }
            fout.close();
            count=0;
            pg1+=1;
            v1.clear();
        }
        for(int i=i2;i<pg1;i++){
            std::string temp_file ="../data/temp/"+ sortedTable->tableName+"_Temporary_"+to_string(i);
            std::string destination_file = "../data/temp/"+sortedTable->tableName+"_Page"+to_string(i);

            // Delete the destination file if it exists
            if (std::filesystem::exists(destination_file)) {
                std::filesystem::remove(destination_file);
            }

            // Rename the temporary file to the destination file
            std::filesystem::rename(temp_file, destination_file);

            bufferManager.deletePage("../data/temp/"+sortedTable->tableName + "_Page" + to_string(i));

        }
    }
    }
    
    return;
}