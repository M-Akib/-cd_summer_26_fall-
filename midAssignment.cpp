#include <iostream>
#include <fstream>
using namespace std;

bool checkExists(string arr[], int n, string value){
    for(int i = 0; i < n; i++){
        if (arr[i] == value){
            return true;
        }
    }
    return false;
}


bool isNumber(string input){
   int len = input.length();

for(int i=0;i<len;i++){
    char current = input[i];
    if(!(current >= '0' && current <= '9') && current != '.'){
     return false;
    }
}

return true;

}

bool check_identifier(string input){
  int len = input.length();
  char current = input[0];
  if(current != '_' && !(current >= 'a' && current <= 'z') && !(current >= 'A' && current <= 'Z')){

    return false;
  }

  for(int i=1;i<len;i++){
     current = input[i];
  if(current != '_' && !(current >= 'a' && current <= 'z') && !(current >= 'A' && current <= 'Z') && !(current >= '0' && current <= '9')){

    return false;
  }

  }

  return true;
}

 string tokenIdentifier(string input){
    string keywords[] = {"cin","cout","int","float","string","char","while","for","if","return","true","false","main"};
    string operators[] = {"+","-","*","/","%",">",">>","<","<<","="};
    string punctuations[] = {";","{","}","(",")","[","]","\""};

 int keywordCount = sizeof(keywords) / sizeof(keywords[0]);
 int operatorCount = sizeof(operators) / sizeof(operators[0]);
 int punctuationCount = sizeof(punctuations) / sizeof(punctuations[0]);

 string separated[100];
 int array_count = 0;

 int length = input.length();

 for(int i=0;i<length; i++){
        string temp = "";
    while(input[i] != ' ' && input[i] != '\n' && input[i] != '\t' && i < length){
        temp += input[i];
        i++;
    }
     if(!checkExists(separated, array_count, temp)){
    separated[array_count] = temp;
    array_count++;
     }
 }

 string tempOutput = "";

 for(int i=0;i<array_count;i++){

       bool found = false;
    for(int j=0;j<keywordCount;j++){
        if(separated[i] == keywords[j]){
           found = true;
           tempOutput += separated[i];
           tempOutput += " ==> keyword \n";
           break;
        }
    }

    if(found){ continue; }

    for(int j=0;j<operatorCount;j++){
        if(separated[i] == operators[j]){
           found = true;
           tempOutput += separated[i];
           tempOutput += " ==> operator \n";
           break;
        }
    }

    if(found){ continue; }

    for(int j=0;j<punctuationCount;j++){
        if(separated[i] == punctuations[j]){
           found = true;
           tempOutput += separated[i];
           tempOutput += " ==> punctuation \n";
           break;
        }
    }

   if(!found){

     if(isNumber(separated[i])){
           tempOutput += separated[i];
           tempOutput += " ==> constant \n";
     }else{
        if(check_identifier(separated[i])){
           tempOutput += separated[i];
           tempOutput += " ==> identifier \n";
        }else{
           tempOutput += "Lexical Error.\n";
          break;
        }
     }
   }

 }

   return tempOutput;

}

int main(){
    ifstream MyReadFile("myFile.txt");

    string line;
    string output;

    while(getline(MyReadFile, line)){
        output += line + " ";
    }

    MyReadFile.close();

    string tempSave = tokenIdentifier(output);

    ofstream MyWriteFile("myOutput.txt");
    MyWriteFile << tempSave;
    MyWriteFile.close();
    cout<<"Lexical Analysis Successful"<<endl;
    return 0;
}
