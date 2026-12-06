# Huffman String Compressor

## What is this?
* This is a project I made, which converts an inputted string into a bit code, then back into a string (the exact same one)
* Here's how it works (SKIP THIS IF YOU AREN'T INTERESTED, ITS MORE TECHNICAL STUFF):
    * STEP 1: Take all the inputs, and counts how many times each one appears
        * It stores all this info in vector of structs (struct name: letter)
        * This struct that holds a char (the character that appears), and an int (frequency of the char in the input)
        * This is then sorted using the inbuilt C++ sort (with a lambda function which I had to learn to use)
    * STEP 2: All the letters are mapped into a huffman (binary) tree
        * A new struct: treenode is created, with parameters that are basically the same as the letters
        * Only differences are:
            * Frequency is renamed to values for clarity with merge nodes
            * Two new parameters are added: pointers to child treenodes
        * All of these are mapped into a huffman tree based on their value
        * Once two are picked, they merge
            * Merging basically makes a new node with the two nodes being merged as children
            * It holds the null character as its char
            * Its value is equal to the sum of the values of the two nodes being merged
        * This is done for every node, until there is only one node left
        * That node gets defined as the root node
    * STEP 3: Get the codes from the huffman tree
        * Traverse through each path of the tree recursively
            * When traversing down left, append 0 to the string that holds the bit code
            * When traversing down right, append 1 to the string that holds the bit code
            * When returning, remove the last character of the string
        * When reaching a leaf node, query a new value into a hashmap that holds a char (key) and a bit value (value)
        * I find this function especially beautiful because of the implementation of recursion
    * STEP 4: Compress the input
        * Goes through every letter in the input, and maps it to a code in the hashmap
        * Turns that into one giant string of ones and zeroes (this is a visual representation of the compressed input)
        * Creates a bunch of packed bits using this giant string
        * These bits are packed into unsigned 8 bit integers, here's how:
            * Create a buffer
            * Loops through each character in the string
            * If it's a zero, shift buffer bits left
            * If it's a one, shift buffer bits left and make the rightmost value 1
            * When the buffer gets full, pushes it into a vector full of unsigned 8-bit integers, empties the buffer, and starts rewriting the buffer
    * STEP 5: Decompress the input
        * Creates an inverse hashmap based on the original hashmap (bitvalue is now key)
        * Reads through the vector of unsigned 8 bit integers
        * Saves the current bit onto a string buffer (for hashmap compatibility)
        * If the current buffer is a key in the inverse hashmap, append the value (char) on the output buffer and clear the buffer
    * STEP 6: Output and Quitting
        * Print the output
        * Optionally you can also have it print each character compressed and its bit code
        * Frees memory and quits program
* The program outputs the entire bit string, the decompressed input (which should be the same), and some visual queues (like "Compressing...") at different parts of the entire program

### Wow, that was a lot

## Why did I make this?
* There's one big reason, and that's to learn
* I wanted to learn some more computer science concepts, and this was honestly perfect
* I learned about:
    * huffman coding (obviously)
    * Binary trees
    * Pointers in C++
    * Hashmaps
    * Bitwise operators
* Sometimes throughout the process I regretted choosing to make this
* Lots of crashouts, I was very confused throughout
* The payout was amazing though, I learned a lot, and got a fully functioning string compressor that operates through bits!

## How can you access this program?
* Through the Github release linked here: <https://github.com/sbhi-cs/String-File-Compressor/releases/tag/V1.0>
* Compatible on Windows, Mac, and Linux
* Download the correct ZIP file from the release page for your Operating System
* Unzip the zip file, and run the executable
     * On Windows: if you get prompted that the executable has been blocked from running, press more info, then run anyways
     * On Mac:
          * If the program is blocked from running, go to settings, and privacy and security
          * Find the notice for the executable file being blocked, and unblock it (I believe it's the option to open anyways)
          * If there's anything wrong about this, please let me know since I don't use MacOS

## How to use
* Just give it a string input
* It will:
    * Compress
    * Output bit string of compressed input
    * Decompress
    * Output decompressed string
    * Output all the characters inputted and their corresponding bit codes


## Next steps
* Turn this into a full file compressor

## Images
Image of the compressor in action:

<img width="1317" height="237" alt="image" src="https://github.com/user-attachments/assets/12b6b9fc-c42d-4dd8-9fbe-cfae6af57084" />
Sorry, this program isn't very photogenic :D

# Hope you find this program cool!
