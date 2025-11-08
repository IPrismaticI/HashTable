#include<iostream>
#include<cstdlib>
#include<string>
#include<cstdio>
using namespace std;
const int TABLE_SIZE = 1000;

class Node
{
	private:
		int key;
		int value;

	public:
		Node(int key, int value)
		{
				this->key = key;
				this->value = value;
		}
		int getKey()
		{
				return key;
		}
		int getValue()
		{
				return value;
		}
};

class Hash_Table
{
private:
	Node **table;
public:
	Hash_Table()
	{
		table = new Node*[TABLE_SIZE];
		for (int i = 0; i < TABLE_SIZE; i++)
			table[i] = NULL;
	}
	~Hash_Table()
	{
        for (int i = 0; i < TABLE_SIZE; i++)
            if (table[i] != NULL)
                delete table[i];
		delete[] table;
    }

	// At Key, insert Data
	void Insert(int key, int value)
	{
		int hash = (key % TABLE_SIZE);
        while (table[hash] != NULL && table[hash]->getKey() != key)
            hash = (hash + 1) % TABLE_SIZE;
        if (table[hash] != NULL)
            delete table[hash];
        table[hash] = new Node(key, value);
	}
	
    // Delete key's data
	void Remove(int key)
	{
		int hash = (key % TABLE_SIZE);
		if (table[hash] != NULL){
			table[hash] = NULL;
			cout << "Data deleted at key " << key << ".";
		} else {
			cout << "No data found at key " << key << ". No changes made.";
		}
	}

    // Get key data
	int Get(int key)
	{
		int hash = (key % TABLE_SIZE);
        while (table[hash] != NULL && table[hash]->getKey() != key)
            hash = (hash + 1) % TABLE_SIZE;
        if (table[hash] == NULL)
            return -1;
        else
            return table[hash]->getValue();
	}
};


int main()
{
    // Create initial stuffs
	int key, value;
    Hash_Table hash;

    // Intro Text
    cout << "--- HASH TABLE ---\n\nStore & View Data using Hash.";

    // Refresh Loop
    string userInput = "";
    bool exitLoop = false;
    while (exitLoop == false){
        // Refresh Data
        key = NULL;
        value = NULL;
        // Command Cycle
        if (userInput == ""){
            // Nothing happens. Its a valid command, technically.
        }else if(userInput == "help"){
            cout << " - List of Commands -";
            cout << "\nHelp : Displays a list of commands (you are reading this now!)";
            cout << "\nAdd : Add data to the table at a given key.";
            cout << "\nDelete : Remove data associated with a provided key.";
            cout << "\nGet : Get a provided key's current data.";
            cout << "\nExit : Closes the software.";
            cout << "\n\n";
        }else if(userInput == "add"){
            cout << "\nWhat would you like added?\n\n";
			cin >> value;
			cout << "\nWhat key would you like to use for this data?\n\n";
			cin >> key;
			hash.Insert(key, value);
            cout << "\nData inserted: Value " << value << " placed at Key " << key;
        }else if(userInput == "delete"){
            cout << "\nWhat Key would you like to clear?\n\n";
			cin >> key;
			hash.Remove(key);
        }else if(userInput == "get"){
            cout << "\nWhat Key would you like to check?\n\n";
			cin >> key;
			if (hash.Get(key) == -1)
			{
				cout << "No data found at key " << key;
			}
			else
			{
				cout << "Key " << key << " = " << hash.Get(key);
			}
        }else if(userInput == "exit"){
            cout << "Shutting down.";
            exitLoop = true;
        }else{
            cout << "Command not recognized.\n\n";
        }

        // Current selection
        cout << "\nType in 'Help' for commands.\n\n";

        // Command prompt
        userInput = "";
        string nuInput;
        cin >> nuInput;

        // Clear case sensitivity.
        for (char c : nuInput) {
            userInput += tolower(c); // Convert each character to lower case
        }
    }
    return 0;
}