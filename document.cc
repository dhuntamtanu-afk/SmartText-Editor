//Craig Barstow 
//Document.cc 
//File containing the functions for the TextEditor class

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;
#include "document.h"
const int DEFCAP = 5;

//Note that the document holds capacity lines, numbered 1... capacity.
//Spot 0 in the array is ignored, so array length is always "capacity+1"

//PRIVATE

bool TextEditor::copy_to_buffer(int start, int end) {  // Copy lines start through end to the buffer.
  int buff_capacity=end-start+1;
  int i,j,k;
  buffer= new string [buff_capacity+1]; 
  for (i=start,j=0; i<=end; i++,j++) { //copy document contents into buffer
    buffer[j]=document[i];
  }
  return true;
}

bool TextEditor::copy_to_document(int start, int end, int location) { // Copy the entire buffer to the document starting at line start.
  int buff_capacity=end-start+1;
  int i,j;
  for (i=location+1,j=0; j<buff_capacity; i++,j++) {
    document[i]=buffer[j]; //copy buffer contents to document
  }
  delete [] buffer;
  buffer = NULL; //set buffer pointer to null so destructor function works properly
  return true;
}

bool TextEditor::open_up(int start, int num_lines) { // Create num_lines empty lines following start.
 int space_left;
 int i;
 space_left = capacity-last_line;
 while (space_left <=num_lines) {
   expand_document();
   space_left = capacity - last_line;
 }
 for (i=last_line; i>start; i--) {
   document[i+num_lines] = document[i];
 }
 last_line += num_lines;
 return true;
}

void TextEditor::expand_document() { // Add more lines to the document array, e.g., double capacity.
 int i;
 capacity *= 2; //double document capacity
   string* temp = new string[capacity+1];
   for (i=0; i<capacity/2; i++) { //copy contents of document into temp
     temp[i]=document[i];
   }
   delete [] document; //delete contents of original document
   document = temp; //set document equal to temp contents of temp
}

// PUBLIC

TextEditor::TextEditor() { //constructor function
 capacity = DEFCAP;
 last_line = 0;
 document = new string[capacity+1];
 buffer = NULL;
 buffer_size = 0;
 modified = false;
}

TextEditor::TextEditor(TextEditor& rhs) { //copy constructor
 document = NULL;
 (*this) = rhs;
}

TextEditor& TextEditor::operator=(TextEditor& rhs) { //overloading assignment
 if ( this != &rhs ) {
   delete [] document;
   last_line = rhs.last_line;
   capacity = rhs.capacity;
   document = new string[capacity];
   for (int i=0; i<last_line; i++) {
     document[i] = rhs.document[i];
   }
 }
 return (*this);
}

TextEditor::~TextEditor() { //destructor function
 delete [] document;
 delete [] buffer;
}

string TextEditor::filename() { // Return current_file.
 return current_file;
}

int TextEditor::get_last_line() { // Return last_line.
 return last_line;
}

bool TextEditor::load_file(string filename) { // Read the file and remember the name in current_file.
 string nextline;
 current_file = filename;
 last_line=0;
 ifstream form (filename.c_str());
 while (getline(form,nextline)) { //while lines can be retrieved, insert them into document array
   insert_line(nextline,last_line);
 }
 form.close();
 return true;
}

bool TextEditor::save_file() { //function to check if saving to a given filename is possible and save it
 if (save_file(current_file)) { 
 return true;
 } else {
   return false;
 }
}

bool TextEditor::save_file (string filename) { // Save the text under the new name; remember the new name in current_file.
 ofstream savefile;
 int i;
 savefile.open(filename.c_str());
 for (i=1; i<=last_line; i++) { //save each line from document arry to file
   savefile << document[i]; 
   savefile << endl;
 }
 savefile.close();
modified = false;
return true;
}

bool TextEditor::insert_line(string newline,int n) { // Insert newline as a new line following line n.
 open_up(n,1);
 document[n+1] = newline;
 if (n > last_line-1) {
   n=last_line+1;
     }
     modified = true;
 return true;
}

bool TextEditor::delete_lines(int start, int end) { // Delete lines from start position to end position.
  int i;
  int num_lines = end-start;
  for (i=start; i<=last_line; i++) { //delete lines from start to end positions
    document[i] = document[i+num_lines+1];
  }
  last_line = last_line-num_lines-1;
  modified = true;
  return true;
}

bool TextEditor::get_line(string& dest, int n) { // Copy line n into dest.
  if (n>last_line) {
    return false;
  }
 dest = document[n];
 return true;
}

bool TextEditor::copy_lines(int start, int end, int location) { //copy lines start through end to follow line location.
  int buff_capacity=end-start+1;
  copy_to_buffer(start,end);
  open_up(location, buff_capacity);
  copy_to_document(start,end,location);
  modified = true;
  return true;
}

bool TextEditor::move_lines(int start, int end, int location) { //move lines between two given lines (start to end) to after the given line location
  if (location<start || location>end) { //make sure new line location isnt between the start and end selections
    copy_lines(start,end,location);
    delete_lines(start,end); //delete the original lines so there aren't duplicates
   modified = true;
    return true;
  } else {
    cout << "Invalid move operation: destination cannot be inside the selected range." << endl;
    return false;
  }
}

bool TextEditor::replace(string oldstr, string newstr, int start, int end) { //replace old word with new word between given lines (start to end)
  int i, j;
  for (i=start; i<=end; i++) { //for each line in the given area
    for(j=0;j<document[i].length(); j++){ //for character in string
      if(document[i].substr(j,oldstr.length())==oldstr){ //if substring found starting at the character position
	document[i].replace(j,oldstr.length(),newstr); //replace old string with new string
      }
    }
  }
  modified = true;
  return true;
}

/// SAVE STATE 
void TextEditor::saveState()
{
redoStack = stack<string>();

string state = "";

for (int i = 1; i <= last_line; i++)
{
    state += document[i];
    state += '\n';
}

undoStack.push(state);
}

//UNDO
void TextEditor::undo()
{
if (undoStack.empty())
{
    cout << "Nothing to undo." << endl;
    return;
}

string current = "";

for (int i = 1; i <= last_line; i++)
{
    current += document[i];
    current += '\n';
}

redoStack.push(current);

string state = undoStack.top();
undoStack.pop();

stringstream ss(state);

string line;
last_line = 0;

while (getline(ss, line))
{
    if (line.empty())
        continue;

    ++last_line;
    document[last_line] = line;
}
}

//REDO
void TextEditor::redo()
{
if (redoStack.empty())
{
    cout << "Nothing to redo." << endl;
    return;
}

string current = "";

for (int i = 1; i <= last_line; i++)
{
    current += document[i];
    current += '\n';
}

undoStack.push(current);

string state = redoStack.top();
redoStack.pop();

stringstream ss(state);

string line;
last_line = 0;

while (getline(ss, line))
{
    if (line.empty())
        continue;

    ++last_line;
    document[last_line] = line;
}
}