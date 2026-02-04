/**********************************************************
 * File: HuffmanEncoding.cpp
 *
 * Implementation of the functions from HuffmanEncoding.h.
 * Most (if not all) of the code that you write for this
 * assignment will go into this file.
 */

/*
SMALL DESCRIPTION:
 
 costumers should enter the password. this password will be turned into int .
 In outputfile numValues will be written diferently. during decompressing if 
 the password is incorect compress will be unsuccessful, reading will crash 
 or decompressed file will be different.




*/




#include "HuffmanEncoding.h"
#include "pqueue.h"
#include <simpio.h>

 /* Function: getFrequencyTable
  * Usage: Map<ext_char, int> freq = getFrequencyTable(file);
  * --------------------------------------------------------
  * Given an input stream containing text, calculates the
  * frequencies of each character within that text and stores
  * the result as a Map from ext_chars to the number of times
  * that the character appears.
  *
  * This function will also set the frequency of the PSEUDO_EOF
  * character to be 1, which ensures that any future encoding
  * tree built from these frequencies will have an encoding for
  * the PSEUDO_EOF character.
  */
Map<ext_char, int> getFrequencyTable(istream& file) {
	Map<ext_char, int> frequency;
	frequency[PSEUDO_EOF]++;
	char chr;
	while (true) {
		file.get(chr);
		if (file.fail())break;
		frequency[chr]++;
	}
	return frequency;
}

/* Function: buildEncodingTree
 * Usage: Node* tree = buildEncodingTree(frequency);
 * --------------------------------------------------------
 * Given a map from extended characters to frequencies,
 * constructs a Huffman encoding tree from those frequencies
 * and returns a pointer to the root.
 *
 * This function can assume that there is always at least one
 * entry in the map, since the PSEUDO_EOF character will always
 * be present.
 */

 // this recursive method makes binary tree
void makeTree(Node*& root, PriorityQueue<Node*>& queue) {
	if (queue.size() == 1) {
		root = queue.dequeue();
		return;
	}
	Node* combined = new Node;
	combined->character = NOT_A_CHAR;
	combined->zero = queue.dequeue();
	combined->one = queue.dequeue();
	combined->weight = combined->zero->weight + combined->one->weight;
	queue.enqueue(combined, combined->weight);
	makeTree(root, queue);
}

Node* buildEncodingTree(Map<ext_char, int>& frequencies) {
	Node* root;
	PriorityQueue<Node*> queue;
	for (ext_char i : frequencies) {
		Node* newNode = new Node;
		newNode->character = i;
		newNode->zero = NULL;
		newNode->one = NULL;
		newNode->weight = frequencies[i];
		queue.enqueue(newNode, newNode->weight);
	}
	makeTree(root, queue);
	return root;
}

/* Function: freeTree
 * Usage: freeTree(encodingTree);
 * --------------------------------------------------------
 * Deallocates all memory allocated for a given encoding
 * tree.
 */
void freeTree(Node* root) {
	if (root == NULL)return;
	freeTree(root->one);
	freeTree(root->zero);
	delete root;
}

// This method adds char and its binary code in the map.
void getChars(Map<ext_char, string>& chars, Node*& encodingTree, string bits) {
	if (encodingTree->one == NULL && encodingTree->zero == NULL) {
		chars[encodingTree->character] = bits;
		return;
	}
	getChars(chars, encodingTree->zero, bits + "0");
	getChars(chars, encodingTree->one, bits + "1");

}


/* Function: encodeFile
 * Usage: encodeFile(source, encodingTree, output);
 * --------------------------------------------------------
 * Encodes the given file using the encoding specified by the
 * given encoding tree, then writes the result one bit at a
 * time to the specified output file.
 *
 * This function can assume the following:
 *
 *   - The encoding tree was constructed from the given file,
 *     so every character appears somewhere in the encoding
 *     tree.
 *
 *   - The output file already has the encoding table written
 *     to it, and the file cursor is at the end of the file.
 *     This means that you should just start writing the bits
 *     without seeking the file anywhere.
 */
void encodeFile(istream& infile, Node* encodingTree, obstream& outfile) {
	Map<ext_char, string> chars;
	getChars(chars, encodingTree, "");
	char ch;
	while (true) {
		infile.get(ch);
		if (infile.fail())break;
		for (char i : chars[ch]) {
			outfile.writeBit(i - '0');
		}
	}
	for (char i : chars[PSEUDO_EOF]) {
		outfile.writeBit(i - '0');
	}
}

/* Function: decodeFile
 * Usage: decodeFile(encodedFile, encodingTree, resultFile);
 * --------------------------------------------------------
 * Decodes a file that has previously been encoded using the
 * encodeFile function.  You can assume the following:
 *
 *   - The encoding table has already been read from the input
 *     file, and the encoding tree parameter was constructed from
 *     this encoding table.
 *
 *   - The output file is open and ready for writing.
 */
void decodeFile(ibstream& infile, Node* encodingTree, ostream& file) {
	Node* root = encodingTree;
	int bit = 0;
	string a = "";
	while (true) {
		bit = infile.readBit();
		if (infile.fail())break;
		encodingTree = bit ? encodingTree->one : encodingTree->zero;
		if (encodingTree->one == NULL || encodingTree->zero == NULL) {
			if (encodingTree->character == PSEUDO_EOF)break;
			file.put(encodingTree->character);
			encodingTree = root;
		}
	}
}

// This method makes some int by combining passwords characters
int  getSomethingFromPassword(string password) {
	int f1 = 1;
	int f2 = 1;
	int something = 0;
	for (char i : password) {
		something += f1^int(i)/2^f2;
		int tmp = f1;
		f1 = f2;
		f2 = f1 + tmp;
	
	}

	return something;
}


/* Function: writeFileHeader
 * Usage: writeFileHeader(output, frequencies);
 * --------------------------------------------------------
 * Writes a table to the front of the specified output file
 * that contains information about the frequencies of all of
 * the letters in the input text.  This information can then
 * be used to decompress input files once they've been
 * compressed.
 *
 * This function is provided for you.  You are free to modify
 * it if you see fit, but if you do you must also update the
 * readFileHeader function defined below this one so that it
 * can properly read the data back.
 */
void writeFileHeader(obstream& outfile, Map<ext_char, int>& frequencies, string password) {
	/* The format we will use is the following:
	 *
	 * First number: Total number of characters whose frequency is being
	 *               encoded.
	 * An appropriate number of pairs of the form [char][frequency][space],
	 * encoding the number of occurrences.
	 *
	 * No information about PSEUDO_EOF is written, since the frequency is
	 * always 1.
	 */

	int something = getSomethingFromPassword(password);

	cout << something << endl;
	 /* Verify that we have PSEUDO_EOF somewhere in this mapping. */
	if (!frequencies.containsKey(PSEUDO_EOF)) {
		error("No PSEUDO_EOF defined.");
	}

	/* Write how many encodings we're going to have.  Note the space after
	 * this number to ensure that we can read it back correctly.
	 */
	
	outfile << frequencies.size() - 1 + something<< ' ';

	/* Now, write the letter/frequency pairs. */
	foreach(ext_char ch in frequencies) {
		/* Skip PSEUDO_EOF if we see it. */
		if (ch == PSEUDO_EOF) continue;

		/* Write out the letter and its frequency. */
		outfile << char(ch) << frequencies[ch] << ' ';
	}
}

/* Function: readFileHeader
 * Usage: Map<ext_char, int> freq = writeFileHeader(input);
 * --------------------------------------------------------
 * Reads a table to the front of the specified input file
 * that contains information about the frequencies of all of
 * the letters in the input text.  This information can then
 * be used to reconstruct the encoding tree for that file.
 *
 * This function is provided for you.  You are free to modify
 * it if you see fit, but if you do you must also update the
 * writeFileHeader function defined before this one so that it
 * can properly write the data.
 */
Map<ext_char, int> readFileHeader(ibstream& infile, string password) {
	/* This function inverts the mapping we wrote out in the
	 * writeFileHeader function before.  If you make any
	 * changes to that function, be sure to change this one
	 * too!
	 */

	int something = getSomethingFromPassword(password);
	cout << something << endl;
	Map<ext_char, int> result;

	/* Read how many values we're going to read in. */
	int numValues;
	infile >> numValues;

	/* Skip trailing whitespace. */
	infile.get();

	/* Read those values in. */
	for (int i = 0; i < abs(numValues - something); i++) {
		/* Get the character we're going to read. */
		ext_char ch = infile.get();
		if (infile.fail()) {
			cout << "decompressing is unsuccessful , PASSWORD IS INCORRECT!" << endl;
			break;
		}
		/* Get the frequency. */
		int frequency;
		infile >> frequency;
		if (infile.fail()) {
			cout << "decompressing is unsuccessful , PASSWORD IS INCORRECT!" << endl;
			break;
		}
		/* Skip the space character. */
		infile.get();
		if (infile.fail()) {
			cout << "decompressing is unsuccessful , PASSWORD IS INCORRECT!" << endl;
			break;
		}
		/* Add this to the encoding table. */
		result[ch] = frequency;
	}

	/* Add in 1 for PSEUDO_EOF. */
	result[PSEUDO_EOF] = 1;

	return result;
}

/* Function: compress
 * Usage: compress(infile, outfile);
 * --------------------------------------------------------
 * Main entry point for the Huffman compressor.  Compresses
 * the file whose contents are specified by the input
 * ibstream, then writes the result to outfile.  Your final
 * task in this assignment will be to combine all of the
 * previous functions together to implement this function,
 * which should not require much logic of its own and should
 * primarily be glue code.
 */
void compress(ibstream& infile, obstream& outfile) {
	
	string pass = "";

	while (true) {
		pass = getLine("enter password: ");
		if (pass.size() <= 6 && pass.size() > 0)break;
		cout << "passwords size Should be at least 1 character, no more than 6" << endl;
	}
	Map<ext_char, int> frequencies = getFrequencyTable(infile);
	Node* root = buildEncodingTree(frequencies);
	writeFileHeader(outfile, frequencies, pass);
	infile.rewind();
	encodeFile(infile, root, outfile);
	freeTree(root);
}

/* Function: decompress
 * Usage: decompress(infile, outfile);
 * --------------------------------------------------------
 * Main entry point for the Huffman decompressor.
 * Decompresses the file whose contents are specified by the
 * input ibstream, then writes the decompressed version of
 * the file to the stream specified by outfile.  Your final
 * task in this assignment will be to combine all of the
 * previous functions together to implement this function,
 * which should not require much logic of its own and should
 * primarily be glue code.
 */
void decompress(ibstream& infile, ostream& outfile) {
	string pass = "";

	while (true) {
		pass = getLine("enter password: ");
		if (pass.size() <=6 && pass.size() > 0)break;
		cout << "passwors size Should be at least 1 character, no more than 6" << endl;
	}


	Map<ext_char, int> frequencies = readFileHeader(infile, pass);
	Node* root = buildEncodingTree(frequencies);
	decodeFile(infile, root, outfile);
	freeTree(root);
}

