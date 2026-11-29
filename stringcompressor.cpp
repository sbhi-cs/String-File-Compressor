#include <iostream>
#include <string>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <unordered_map>

// struct definitions
struct letter
{
    char character;
    int frequency;
};

struct treenode
{
    char character; // leave empty if its a merged node instead of a value node for a char
    int value; // this is frequency but if its a merged node then its just the value
    bool ismerged = false; // to see if we can merge/operate on this specific treenode or if its alr been merged
    treenode *childright = NULL;
    treenode *childleft = NULL; // both children for binary tree
};

// function prototypes
void countletters(std::string input, std::vector<letter> &letters);
treenode* findsmallesttreenode(std::vector<treenode*> treenodestorage, treenode* merge1, treenode* merge2);
void gettreevalues(treenode* currnode, std::string &bitvalue, std::unordered_map<char, std::string> &codes);
std::string encode(std::string input, std::unordered_map<char, std::string> codes);

int main(void)
{
    // variable definitions
    std::string input; // this guy holds the input
    std::vector<letter> letters; // this guy holds all the letters + their frequency

    // takes input and stores it in the input string
    std::cout << "Give me a word, sentence, or piece of text: ";
    std::getline(std::cin, input);

    // PART 1: Letter Frequency Calculation
    // counts letters and stores it in the letters vector (which letter and its frequency)
    countletters(input, letters);

    // sorts the letters based on letter frequency from least to most frequent
    std::sort(letters.begin(), letters.end(), [](letter first, letter second) {return first.frequency < second.frequency;});

    // PART 2: Creation of Huffman Tree

    std::vector<treenode*> treenodestorage; // this guy stores all the tree nodes so they can exist and be referenced properly
    
    for(size_t i = 0; i < letters.size(); i++)
    {
        treenode* temp = new treenode;
        temp->character = letters[i].character;
        temp->value = letters[i].frequency;
        temp->ismerged = false;
        temp->childright = nullptr;
        temp->childleft = nullptr;
        // this takes some memory from the heap for temp so we can store in the vector

        treenodestorage.push_back(temp);
    }

    treenode* rootnode;

    bool treemade = false;
    if(treenodestorage.size() < 2)
    {
        if(treenodestorage.size() <= 0)
        {
            std::cout << "Not enough values to make the tree\n"; // when no values just do this
            return 2;
        }
        else if(treenodestorage.size() == 1) // if theres only one value
        {
            rootnode = treenodestorage[0]; // make that the rootnode
        } // PT1 OF THE FIX OF THE EDGE CAES (1 CHAR)
        treemade = true;
        // if theres just one or no values to make the tree with set treemade to true
    }

    while(!treemade) // while tree isn't fully made yet
    {
        bool onenodeleft = false; // do i ever even use this?

        treenode* merge1 = nullptr;
        treenode* merge2 = nullptr; // creates 2 treenodes which will be the 2 lowest valued ones in the array to merge
        
        merge1 = findsmallesttreenode(treenodestorage, merge1, merge2); // will never return as nullptr since there will always be one non-merged node always
        merge2 = findsmallesttreenode(treenodestorage, merge1, merge2);

        if(merge1 != nullptr && merge2 != nullptr) // checks if any of the merges are null, so it won't merge if thats the case
        { 
            // merge time!! this is the merge function
            
            treenode* temp = new treenode; // create a new treenode off the heap
            temp->character = '\0'; // sets its char to null since it doesnt have one so null terminator is best option i think
            temp->childleft = merge1;
            temp->childright = merge2; // set its 2 children (pointers) as merge1 and merge2
            temp->value = merge1->value + merge2->value; // combine the values of merge1 and 2 for the merge nodes value
            treenodestorage.push_back(temp); // append the merged node to the vector

            merge1->ismerged = true;
            merge2->ismerged = true; 
            // set the merge1 and 2 to ismerged \
            (since they point to the values in the vector treenodestorage, it changes those values which is what we want)
        }

        int notmergedcount = 0; // initializes variable for search
        for(size_t i = 0; i < treenodestorage.size(); i++) // checks if theres only one node left that hasnt been merged yet
        {
            if(!treenodestorage[i]->ismerged)
            {
                notmergedcount++; // increments notmergedcount for every node that isn't merged
            }
            if(notmergedcount >= 2)
            {
                break; // if over 2 things have been merged break out of loop
            }
        }
        if(notmergedcount == 1) // if notmergedcount is exactly one
        {
            onenodeleft = true;
            for(size_t i = 0; i < treenodestorage.size(); i++)
            {
                if(!treenodestorage[i]->ismerged) // theres definetly a better way to write this search..
                {
                    rootnode = treenodestorage[i]; // turn that one into the root node
                    break;
                }
            }
        }
        if(onenodeleft)
        {
            std::cout << "Tree Formed\n"; // only when theres one unmerged node left (root) the tree is formed
            treemade = true;
            break;
        }
    }

    // PART 3: GETTING BIT VALUES FROM THE TREE

    std::string bitvalue; // string that will hold the bit code of a node when going down the tree
    std::unordered_map<char, std::string> codes; // hashmap that saves the char (as a key) and the code (string)
    std::unordered_map<std::string, char> decodes; // opposite hashmap for decoding rather than encoding
    // string might change to packed bits later
    // hashmap is also whats used to encode afterwards and print

    if(treenodestorage.size() == 1 && rootnode == treenodestorage[0]) // incase theres only one char (root node)
    {
        codes.insert({treenodestorage[0]->character, "0"}); 
        // puts the only character into the hashmap with the shortest huffman value
        // i can do this manually since theres only one thing to input, and its always treenodestorage[0] bcoz theres only one char in there!!!
    } // PT2 OF THE FIX OF EDGE CASE (1 CHAR)
    else 
    { // this is if theres actually a tree, call the function
        gettreevalues(rootnode, bitvalue, codes);
    }

    // PART 4: ENCODING AND COMPRESSION OF THE INPUT

    std::cout << "Compressing...\n"; // purely visual

    std::string encodedstring = encode(input, codes); // this guy will hold the encoded string, which we get from encode function

    std::vector<uint8_t> packedbits; // stores all the packed bits
    int bitcount = 0; // number of total bits (useful for decompressing loop)
    uint8_t bufferbits = 0; // buffer for the encoding/decoding
    for(size_t i = 0; i < encodedstring.size(); i++)
    {
        bufferbits <<= 1; // shift buffer to the left by 1
        if(encodedstring[i] == '1')
        {
            bufferbits |= 1; // switches the final bit to 1 if the encoded value is 1 (to pack the 1 in it)
        }
        bitcount++; // increment bitcount

        if((bitcount % 8) == 0)
        {
            packedbits.push_back(bufferbits);
            bufferbits = 0;
            // if the buffer is full, adds it to the packedbits vector, then resets its value
        }
    }
    if(bitcount % 8 != 0)
    {
        bufferbits <<= (8 - (bitcount % 8));
        packedbits.push_back(bufferbits);
        // gets the rest of the unsaved bits into the vector
    }
    bufferbits = 0; // not used again but just being safe and code is cleaner i think

    std::cout << "Code: " << encodedstring << "\n"; // print encoded

    // PART 5: DECOMPRESSING

    std::cout << "Decompressing...\n"; // again, just visual

    for(auto item : codes) // loops through every key/val in codes, item stored the current key/val pair its looping over
    {
        decodes.insert({item.second, item.first}); 
        // insert it opposite to codes, string first (key) then char(val)
        // item.first and item.second just mean the key and value of codes respectively
    }

    std::string decodedstring; // = decode(encodedstring, decodes); keep this just in case and delete when shipping if it works with bitwise
    std::string stringbuffer; // for hashmap lookup

    for(int i = 0; i < bitcount; i++)
    {
        bufferbits <<= 1; // i dont even think i need the buffer here (shifts to the left one)

        if((packedbits[i / 8] >> (7 - (i % 8)) & 1) == 1) // isolate bit and checks if its equal to 1
        {
            stringbuffer.push_back('1');
            // save 1 to string buffer
        }
        else // if bit is equal to 0
        {
            stringbuffer.push_back('0'); // save 0 to stringbuffer
        }

        if(decodes.contains(stringbuffer)) // checks if current buffer is a key in the hashmap
        {
            decodedstring.push_back(decodes[stringbuffer]);
            stringbuffer.clear();
            // if so, add a new char to the stringbuffer (value of key), and clear buffer
        }
    }

    // PART 6: OUTPUT, MEMORY FREEING, AND PROGRAM QUIT

    std::cout << decodedstring << "\n";

    std::string outputvalcheck;
    std::cout << "Do you want to see all the huffman binary codes for the characters? (Y/N) ";
    std::cin >> outputvalcheck;

    if((outputvalcheck[0] == 'y' || outputvalcheck[0] == 'Y') && outputvalcheck.size() == 1)
    {
        for(auto item : codes)
        {
            std::cout << "Code: " << item.second << " For Character: " << item.first << "\n";
        }
    }

    std::cout << "Type anything to quit: ";
    std::cin >> outputvalcheck;

    std::cout << "Quitting...\n";
    // MEMORY FREEING
    for(size_t i = 0; i < treenodestorage.size(); i++)
    {
        delete treenodestorage[i];
    }
    treenodestorage.clear();

    return 0;
}


// function definitions
void countletters(std::string input, std::vector<letter> &letters) // this function counts each character and their frequency
{
    // function variable definitions
    std::size_t length = input.length(); // this guy holds the length of the inputted string
    bool found = false; // this guy holds a checker if the current letter is already in the vector

    for(std::size_t i = 0; i < length; i++)
    {
        found = false; // reset found to false
        
        if(i == 0)
        {
            letters.push_back({input[i], 1}); // appends a value to vector: {character, frequency}
        } 
        // checks if the vector is empty and if so puts in the current letter input
        // also sets frequency to 1 since its the first time that letter is in, so frequency is always 1

        else
        {
            for(std::size_t j = 0; j < letters.size(); j++) // loops through all characters in letters vector
            {
                if(input[i] == letters[j].character) // checks if current char in input already is stored in the letters vector
                {
                    letters[j].frequency++; // increment the vector letter frequency by 1
                    found = true; // set found to true (useful for a conditionnal later)
                    break; // break out of the loop
                }
            }
            if(found) // if character was alr in vector
            {
                found = false;
                continue;
            } // go to next loop iteration
            letters.push_back({input[i], 1});
            // append the current character to the vector
            // again, frequency of 1
            // characters only reach this far if they aren't yet in the vector
            // the if(found) filters them out
        }
    }
    return;
}

treenode* findsmallesttreenode(std::vector<treenode*> treenodestorage, treenode* merge1, treenode* merge2)
{
    treenode* smallest = nullptr; // for the for loop to check which val is the smallest

    for(size_t i = 0; i < treenodestorage.size(); i++) // iterates between each treenode in treenodestorage to find smallest value one
    {
        if(smallest == nullptr) // on the case that smallest hasnt been given a val to compare against yet
        {
            if(!treenodestorage[i]->ismerged) // if the current vector treenode isn't merged yet
            {
                if(treenodestorage[i] != merge1 && treenodestorage[i] != merge2) // if the current vector treenode isnt merge1 or merge2
                {
                    smallest = treenodestorage[i]; // set smallest as current treenode in the vector
                } // i might have to clean this up i hate more than 2 nested if statements
            }
            else
            {
                continue; // if the treenode isn't merged (or isnt merge1 or merge2)
            }
        }
        else // if smallest actually has a value (isn't a nullptr) which means we can compare it to check if anything is smaller
        {
            if(treenodestorage[i]->value < smallest->value && !treenodestorage[i]->ismerged && treenodestorage[i] != merge1 && treenodestorage[i] != merge2)
            // quick breakdown: current treenodestorage value must be less than the current smallest value, cant be merged, or equal to any of the current merged
            {
                smallest = treenodestorage[i];
            }
        }
    }
    return smallest;
}

void gettreevalues(treenode* currnode, std::string &bitvalue, std::unordered_map<char, std::string> &codes)
{
    // this function will recursively search through the tree to generate the huffman code

    if(currnode->character == '\0') // null terminator means it has children, which means it will recurse
    {
        if(currnode->childleft != nullptr) // check if left child isnt null
        {
            bitvalue.append("1"); // append 1 on the string bitvalue code (1 is left)
            gettreevalues(currnode->childleft, bitvalue, codes); // recurse on left node
            bitvalue.pop_back(); // after returned, remove last letter from string bitvalue code
        }
        if(currnode->childright != nullptr) // now check if right child isnt null
        {
            bitvalue.append("0"); // append 0 on the string bitvalue code (0 is right)
            gettreevalues(currnode->childright, bitvalue, codes); // recurse on right node
            bitvalue.pop_back(); // after returned, remove last letter from string bitvalue code
        }
    }
    else // in case of a leaf node (since no null terminator as char)
    {
        // add current character (curr->character) and code (bitvalue string) to hashmap
        codes.insert({currnode->character, bitvalue});
        return; // return to previous function since recursion
    } // the leaf node basically acts as a base case
}

std::string encode(std::string input, std::unordered_map<char, std::string> codes)
{
    std::string encoded;

    for(size_t i = 0; i < input.size(); i++)
    {
        if(codes.contains(input[i]))
        {
           encoded.append(codes[input[i]]); 
        }
    }
    return encoded;
}