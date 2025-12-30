#include"global.h"
/**
 * @brief File contains method to process SORT commands.
 * 
 * syntax:
 * R <- SORT relation_name BY column_name IN sorting_order
 * 
 * sorting_order = ASC | DESC 
 */
bool syntacticParseSORT(){
    logger.log("syntacticParseSORT");
    int n = tokenizedQuery.size();
    bool in = false;
    int ind=-1;
    for(int i=0;i<n;i++){
        if(tokenizedQuery[i]=="IN"){
            in = true;
            ind = i;
            break;
        }
    }
    if(tokenizedQuery[2]!="BY"){
        cout<<"SYNATX ERROR"<<endl;
        return false;
    }
    parsedQuery.queryType = SORT;
    parsedQuery.sortRelationName = tokenizedQuery[1];
    int i = 3;
    while(tokenizedQuery[i]!="IN"){
        parsedQuery.sortColumns.push_back(tokenizedQuery[i]);
        i++;
    }
    i++;
    vector<string> sortingStrategy;
    while(i<n){
        sortingStrategy.push_back(tokenizedQuery[i]);
        i++;
    }
    for(int i=0;i<sortingStrategy.size();i++){
        if(sortingStrategy[i] == "ASC")
            parsedQuery.sortStrategy.push_back(ASC);
        else if(sortingStrategy[i] == "DESC")
            parsedQuery.sortStrategy.push_back(DESC);
        else{
            cout<<"SYNTAX ERROR"<<endl;
            return false;
        }   
    }
    return true;
}

bool semanticParseSORT(){
    logger.log("semanticParseSORT");
    if(!tableCatalogue.isTable(parsedQuery.sortRelationName)){
        cout<<"SEMANTIC ERROR: Relation doesn't exist"<<endl;
        return false;
    }
    int n = parsedQuery.sortColumns.size();
    for(int i=0;i<n;i++){
        string sortColumnName = parsedQuery.sortColumns[i];
        if(!tableCatalogue.isColumnFromTable(sortColumnName, parsedQuery.sortRelationName)){
            cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
            return false;
        }
    }
    return true;
}
vector<int> colind;
static bool sortComparator(vector<int> a, vector<int> b) {
    for(int i=0;i<colind.size();i++){
        if(a[colind[i]]!=b[colind[i]]){
    if (parsedQuery.sortStrategy[i]==ASC){
        return a[colind[i]] < b[colind[i]];}
    else if (parsedQuery.sortStrategy[i]==DESC){
        return a[colind[i]] > b[colind[i]];}
        }
    }
    return false;
}
struct sortComparator1 {
    bool operator()(const pair<vector<int>,int>& a, const pair<vector<int>,int>& b) const {
        for(int i=0;i<colind.size();i++){
            if(a.first[colind[i]]!=b.first[colind[i]]){
        if (parsedQuery.sortStrategy[i] == ASC) {
            return a.first[colind[i]] > b.first[colind[i]];  // Min-heap for ASC
        } else  if (parsedQuery.sortStrategy[i] == DESC) {
            return a.first[colind[i]] < b.first[colind[i]];  // Max-heap for DESC
            }
        }
        }
        return false;
    }
};
void executeSORT(){
    logger.log("executeSORT");
    Table* table = tableCatalogue.getTable(parsedQuery.sortRelationName);
    for(int i=0;i<parsedQuery.sortColumns.size();i++){
        colind.push_back(table->getColumnIndex(parsedQuery.sortColumns[i]));
    }
    int count=0;
    Cursor cursor1=table->getCursor();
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
        if(count==table->maxRowsPerBlock){
            sort(v.begin(),v.end(),sortComparator);
            bufferManager.writePage(table->tableName, pg, v, count);
            bufferManager.deletePage("../data/temp/"+table->tableName + "_Page" + to_string(pg));
            v.clear();
            count=0;
            pg+=1;
        }
    }
    if (v.size() > 0) {
        sort(v.begin(), v.end(), sortComparator);
        bufferManager.writePage(table->tableName, pg, v, count);
        bufferManager.deletePage("../data/temp/"+table->tableName + "_Page" + to_string(pg));
        count = 0;
        v.clear();
        pg+=1;
    }
    int mergiters = ceil(log((int)table->blockCount) / log(9));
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
        pageCursor.push_back(Cursor(table->tableName,i));
        arr[i]=0;
    }
    priority_queue<pair<vector<int>,int>,vector<pair<vector<int>,int>>,sortComparator1> pq;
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
        if(count==table->maxRowsPerBlock){
            ofstream fout("../data/temp/"+table->tableName+"_Temporary_"+to_string(pg1), ios::trunc);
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


        if(arr[pp.second]!=(nsz)*table->maxRowsPerBlock){
            vector<int> row1=pageCursor[pp.second].getNext();
            if(!row1.empty()){
            pq.push({row1,pp.second});}
        }
    }
    if(v1.size()>0){
    ofstream fout("../data/temp/"+table->tableName+"_Temporary_"+to_string(pg1), ios::trunc);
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
            std::string temp_file ="../data/temp/"+ table->tableName+"_Temporary_"+to_string(i);
            std::string destination_file = "../data/temp/"+table->tableName+"_Page"+to_string(i);

            // Delete the destination file if it exists
            if (std::filesystem::exists(destination_file)) {
                std::filesystem::remove(destination_file);
            }

            // Rename the temporary file to the destination file
            std::filesystem::rename(temp_file, destination_file);

            bufferManager.deletePage("../data/temp/"+table->tableName + "_Page" + to_string(i));

        }
    }
    }
    colind.clear();
    return;
}