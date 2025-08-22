#include<iostream>
#include<string>
#include<fstream>
#include <windows.h>
using namespace std;
#define maxcontacts 50
#define maxusers 100
struct contact {
	string name;
	string phone;
	string email;
	string category;
};
struct user {
	string username;
	string password;
	contact contacts[maxcontacts];
	int contactcount = 0;
	int familycounter = 0;
	int workcounter = 0;
	int friendcounter = 0;
};
user users[maxusers];

int usercount = 0;
int currentuserindex = -1;
string tab = "\t\t\t\t\t  ";

void clearScreen() {
	system("cls");
	cout << tab << "C O N T A C T   M A N A G E M E N T   S Y S T E M \n" << endl;
}
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);


bool askTocontinue(string message) {
	char answer;
	while (true) {
		cout << tab << message;
		cout << tab << "->";
		cin >> answer;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << endl << tab << " Invalid input :( ,please enter y or n :(\n";
			continue;
		}
		cin.ignore(1000, '\n');
		if (answer == 'y' || answer == 'Y') {
			return true;
		}
		else if (answer == 'n' || answer == 'N') {
			return false;
		}
		else {
			cout << endl << tab << " Invalid input :( , please enter ('y' or 'n').\n";
		}
	}
}
void readFromFile() {
	ifstream infile("data.txt");
	if (!infile) {
		cout << "No data file found.\n";
		return;
	}

	string line;
	while (getline(infile, line)) {
		if (line.empty() || line == "#") continue;
		if (usercount >= maxusers) break;

		size_t pos = line.find(':');
		if (pos == string::npos) continue;

		users[usercount].username = line.substr(0, pos);
		users[usercount].password = line.substr(pos + 1);
		users[usercount].contactcount = 0;
		users[usercount].familycounter = 0;
		users[usercount].friendcounter = 0;
		users[usercount].workcounter = 0;

		while (getline(infile, line) && line != "#") {
			if (line == "------------------------------") continue;
			if (users[usercount].contactcount >= maxcontacts) break;

			contact c;

			
			if (line.find("Contact Name: ") == 0)
				c.name = line.substr(14);
			getline(infile, line); if (line.find("Phone       : ") == 0)
				c.phone = line.substr(14);
			getline(infile, line); if (line.find("Email       : ") == 0)
				c.email = line.substr(14);
			getline(infile, line); if (line.find("Category    : ") == 0)
				c.category = line.substr(14);

			// حفظ الكونتاكت
			users[usercount].contacts[users[usercount].contactcount++] = c;

			// تحديث العدادات
			if (c.category == "family") users[usercount].familycounter++;
			else if (c.category == "friend") users[usercount].friendcounter++;
			else if (c.category == "work") users[usercount].workcounter++;
		}

		usercount++;
	}

	infile.close();
}
void writeToFile() {
	ofstream outfile("data.txt");
	if (!outfile) {
		cout << " Error opening file for writing.\n";
		return;
	}

	for (int i = 0; i < usercount; i++) {
		outfile << users[i].username << ":" << users[i].password << "\n";

		for (int j = 0; j < users[i].contactcount; j++) {
			contact& c = users[i].contacts[j];
			outfile << "Contact Name: " << c.name << "\n";
			outfile << "Phone       : " << c.phone << "\n";
			outfile << "Email       : " << c.email << "\n";
			outfile << "Category    : " << c.category << "\n";
			outfile << "------------------------------\n";
		}

		outfile << "#\n";
	}

	outfile.close();
	// علشان الملف يفتح تلقائيًا وتشوفيه
	system("start data.txt");
}
void editofcounters(string oldcategory, int index) {
	if (oldcategory != users[currentuserindex].contacts[index].category) {
		if (oldcategory == "family") {
			users[currentuserindex].familycounter--;
		}
		else if (oldcategory == "friend") {
			users[currentuserindex].friendcounter--;
		}
		else if (oldcategory == "work") {
			users[currentuserindex].workcounter--;
		}
		if (users[currentuserindex].contacts[index].category == "family") {
			users[currentuserindex].familycounter++;
		}
		else if (users[currentuserindex].contacts[index].category == "friend") {
			users[currentuserindex].friendcounter++;
		}
		else if (users[currentuserindex].contacts[index].category == "work") {
			users[currentuserindex].workcounter++;
		}

	}
}
void printfun(int index) {

	cout << tab << "Name: " << users[currentuserindex].contacts[index].name << endl;
	cout << tab << "Email: " << users[currentuserindex].contacts[index].email << endl;
	cout << tab << "Phone: " << users[currentuserindex].contacts[index].phone << endl;
	cout << tab << "Category: " << users[currentuserindex].contacts[index].category << endl;
}
string lowercasefun(string searchname) {
	// stringvariable.length() --> returns the number of characters in a string.
	// tolower() --> converts a single uppercase character to lpwercase.
	// in c++ a string can be treated as an array of characters.
	for (int i = 0;i < searchname.length();i++) {
		searchname[i] = tolower(searchname[i]);
	}
	return searchname;
}
// to return more than one value , index is passed by reference 
bool searchbynamefun(string searchname, int& index) {

	// to prevent the bug of all contacts appearing if you enter only 
	if (searchname.find_first_not_of(' ') == string::npos) {
		return false;
	} 

	bool isfound = false;
	int matchcount = 0;
	// array of indices of contacts that have the same name
	int arrofindices[maxcontacts];

	string loweredsearchname, loweredcontactname;
	loweredsearchname = lowercasefun(searchname);
	// store the indices of the contacts of the same name
	for (int i = 0;i < users[currentuserindex].contactcount;i++) {
		loweredcontactname = lowercasefun(users[currentuserindex].contacts[i].name);
		if (loweredcontactname.find(loweredsearchname) != string::npos) {
			arrofindices[matchcount] = i;
			matchcount++;
		}
	}
	if (matchcount == 0) {
		isfound = false;
	}
	else if (matchcount == 1) {
		index = arrofindices[0];
		isfound = true;
	}
	// display all the contacts of the same name
	else
	{
		while (true) {
			clearScreen();
			cout << endl << tab << "There are multiple contacts of the same name ,please choose the contact that you want .\n";
			for (int i = 0; i < matchcount;i++) {
				cout << tab << i + 1 << "- Name :" << users[currentuserindex].contacts[arrofindices[i]].name << endl;
				cout << tab << " Phone :" << users[currentuserindex].contacts[arrofindices[i]].phone << endl;
				cout << tab << " Email :" << users[currentuserindex].contacts[arrofindices[i]].email << endl;
				cout << tab << " Category :" << users[currentuserindex].contacts[arrofindices[i]].category << endl;
				cout << tab << "-------------------------------------------------------\n\n";
			}
			int choice;
			cout << tab << "->";
			cin >> choice;
			// input validation 
			if (cin.fail()) {
				cin.clear();
				cin.ignore(1000, '\n');
				cout << tab << "Invalid Input :( ,Please enter a valid choice.\n\n";
				Sleep(2000);
				continue;
			}
			cin.ignore(1000, '\n');
			if (choice<1 || choice>matchcount) {
				cout << tab << "invalid choice :( ,please enter a valid choice.\n";
				Sleep(2000);
				continue;
			}
			index = arrofindices[choice - 1];
			isfound = true;
			break;
		}
	}
	return isfound;
}
string getValidCategory() {
	string category;
	while (true) {
		cout << endl << tab << " Please enter the category (family/friend/work):\n";
		cout << tab << "->";
		getline(cin, category);
		category = lowercasefun(category);

		if (category == "family" || category == "friend" || category == "work") {
			return category;
		}
		else {
			cout << endl << tab << " Invalid category :( , Please try again.\n";
		}
	}
}
void signupfun() {
	string tempusername;
	string temppassword;
	while (true) {
		clearScreen();
		bool ifexist = false;
		if (usercount == maxusers) {
			cout << tab << "The maximum number of users has been reached :( ,Please try again later .\n";
			Sleep(2000);
			return;
		}
		cout << tab << "Enter your username,(or type 'exit' to cancel)\n";
		cout << tab << "->";
		getline(cin, tempusername);
		// ensure that the username is not empty
		if (tempusername.empty()) {
			cout << tab << "Username can't be empty :( , Please try again.\n";
			Sleep(2000);
			clearScreen();
			continue;
		}
		tempusername = lowercasefun(tempusername);
		if (tempusername == "exit") {
			cout << tab << "Sign up canceled\n\n";
			Sleep(2000);
			return;
		}
		for (int i = 0;i < usercount;i++) {
			if (users[i].username == tempusername) {
				cout << tab << "Username already exists :( ,Please try a different one.\n";
				Sleep(2000);
				ifexist = true;
				break;
			}
		}
		if (ifexist) {
			continue;
		}

		cout << tab << "Enter your Password.\n";
		cout << tab << "->";
		getline(cin, temppassword);
		if (temppassword.empty()) {
			cout << tab << "Password can't be empty :( , Please try again.\n";
			Sleep(2000);
			clearScreen();
			continue;
		}
		// store the data in the array after validation 
		users[usercount].password = temppassword;
		users[usercount].username = tempusername;
		// intialization of variables to each user 
		users[usercount].contactcount = 0;
		users[usercount].familycounter = 0;
		users[usercount].friendcounter = 0;
		users[usercount].workcounter = 0;
		// store the index of the current user 
		currentuserindex = usercount;
		usercount++;
		cout << tab << "Account created successfully! logged in as " << " " << users[currentuserindex].username;
		cout << " :)" << endl << endl;
		Sleep(2000);
		break;

	}
	return;
}
bool signinfun() {
	clearScreen();
	string enteredusername, enteredpassword;
	bool isfound = false;
	cout << tab << "Enter your username\n";
	cout << tab << "->";
	getline(cin, enteredusername);
	enteredusername = lowercasefun(enteredusername);
	cout << tab << "Enter your Password\n";
	cout << tab << "->";
	getline(cin, enteredpassword);
	for (int i = 0;i < usercount;i++) {
		if (enteredusername == users[i].username && enteredpassword == users[i].password) {
			isfound = true;
			currentuserindex = i;
			break;
		}
	}
	return isfound;


}
void editfun() {
	string searchname;
	int index;
	do {
		clearScreen();
		cout << endl << tab << "<  ------------ Edit Contacts :) ------------>\n\n";
		cout << tab << "Enter the name of the contact that you want to edit \n\n ";
		cout << tab << "->";
		getline(cin, searchname);
		if (searchbynamefun(searchname, index)) {
			cout << tab << "the contact the you want to edit\n";
			printfun(index);
			while (true) {
				string tempname;
				string tempphone;
				string tempemail;
				bool isexist = false;

				cout << endl << tab << " Please enter the new name :\n";
				cout << tab << "->";
				getline(cin, tempname);
				// ensure that the name is not empty
				if (tempname.empty()) {
					cout << tab << "Name can't be empty :( , Please try again.\n";
					Sleep(2000);
					clearScreen();
					continue;
				}

				cout << endl << tab << " Please enter the new phone\n";
				cout << tab << "->";
				getline(cin, tempphone);
				bool isValid = true;
				for (char c : tempphone) {
					// to ensure that all inputs are numbers only
					if (!isdigit(c)) { 
						isValid = false;
						break;
					}
				}
				// to ensure that the number is 11 digits
				if (!isValid || tempphone.empty() || tempphone.length() != 11) {
					cout << endl << tab << "Phone must be 11 digits and numbers only :( , Try again.\n";
					Sleep(2000);
					clearScreen();
					continue;
				}
				// to ensure that the phone is available 
				for (int i = 0;i < users[currentuserindex].contactcount;i++) {
					if (i == index) continue;
					if (users[currentuserindex].contacts[i].phone == tempphone) {
						cout << tab << " This phone is already associated with another contact :( , Please try a different one.\n";
						Sleep(2000);
						clearScreen();
						isexist = true;
						break;
					}
				}
				if (isexist) {
					continue;
				}
				isexist = false;
				cout << endl << tab << " Please enter the new email\n";
				cout << tab << "->";
				getline(cin, tempemail);
				// ensure that the email is not empty
				if (tempemail.empty()) {
					cout << tab << "Email can't be empty :( ,  Please try again.\n";
					Sleep(2000);
					clearScreen();
					continue;
				}
				// to ensure that the email is available 
				for (int i = 0;i < users[currentuserindex].contactcount;i++) {
					if (i == index) continue;
					if (users[currentuserindex].contacts[i].email == tempemail) {
						cout << tab << " This email is already associated with another contact :( , Please try a different one .\n";
						Sleep(2000);
						clearScreen();
						isexist = true;
						break;
					}
				}
				if (isexist) {
					continue;
				}
				// store the data in the array after validation
				users[currentuserindex].contacts[index].name = tempname;
				users[currentuserindex].contacts[index].phone = tempphone;
				users[currentuserindex].contacts[index].email = tempemail;

				string oldcategory = users[currentuserindex].contacts[index].category;
				users[currentuserindex].contacts[index].category = getValidCategory();
				editofcounters(oldcategory, index);
				cout << tab << "The contact has been successfully edited :)\n";
				cout << tab << "------------------------------------------\n";
				break;
			}
		}
		else {
			cout << tab << "No contact found with this name :(\n";
		}
	} while (askTocontinue(" Do you want to edit another contact? ( y or n)  :) \n"));
}
void deletefun() {
	string searchname;
	int index;

	do {
		clearScreen();
		cout << endl << tab << "  ------------ Delete cotacts :)------------\n\n";
		cout << tab << "Enter the name of the contact that you want to delete:\n";
		cout << tab << "->";
		getline(cin, searchname);
		if (searchbynamefun(searchname, index)) {
			string oldcategory = users[currentuserindex].contacts[index].category;
			for (int i = index; i < users[currentuserindex].contactcount - 1; i++) {
				users[currentuserindex].contacts[i] = users[currentuserindex].contacts[i + 1];
			}
			users[currentuserindex].contactcount--;
			cout << endl << tab << "Contact deleted!" << endl;
			// edit the counters after delete the current contact 
			if (oldcategory == "family") users[currentuserindex].familycounter--;
			else if (oldcategory == "friend") users[currentuserindex].friendcounter--;
			else if (oldcategory == "work") users[currentuserindex].workcounter--;
		}
		else
		{
			cout << tab << " Contact not found with this name :(\n";

		}

	} while (askTocontinue(" Do you want to delete another contact? (y/n)\n"));
}
void searchfun() {
	int choice, index;
	string searchname, searchphone, searchemail;

	do {
		clearScreen();
		cout << tab << "  <------------ Search Contacts :) ------------>\n\n";
		bool isfound = false;
		cout << tab << "Search for contact by:\n\n";
		cout << tab << "1==> search by name.\n";
		cout << tab << "2==> Search by phone.\n" << tab << "3==> Search by email.\n\n";
		cout << tab << "->";
		cin >> choice;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << tab << "Invalid Input :(\n\n";
			continue;
		}
		cin.ignore();
		switch (choice) {
		case 1: {
			cout << tab << "Enter the name of the contact.\n";
			cout << tab << "->";
			getline(cin, searchname);
			if (searchbynamefun(searchname, index)) {
				cout << endl << tab << "------------**Contact found**------------\n";
				printfun(index);
			}
			else {
				cout << tab << "No contact found with this name :(\n";
			}
			break;
		}
		case 2: {
			cout << tab << "Enter the phone of the contact.\n";
			cout << tab << "->";
			getline(cin, searchphone);
			for (int i = 0; i < users[currentuserindex].contactcount; i++) {
				if (users[currentuserindex].contacts[i].phone == searchphone) {
					index = i;
					isfound = true;
					break;
				}
			}
			if (isfound) {
				cout << endl << tab << "------------**Contact found**------------\n";
				printfun(index);
			}
			else
			{
				cout << tab << "No contact found with this phone :(\n";

			}
			break;
		}
		case 3: {
			cout << tab << "Enter the email of the contact.\n";
			cout << tab << "->";
			getline(cin, searchemail);
			for (int i = 0; i < users[currentuserindex].contactcount; i++) {
				if (users[currentuserindex].contacts[i].email == searchemail) {
					index = i;
					isfound = true;
					break;
				}
			}
			if (isfound) {
				cout << endl << tab << "------------**Contact found**------------\n";
				printfun(index);
			}
			else
			{
				cout << tab << "No contact found with this email :(\n";
			}
			break;
		}
		default: {
			cout << tab << "Invalid choice :(\n";
			break;
		}
		}

	} while (askTocontinue(" Do you want to search for another contact ? (y/n) \n"));
}
void addfun() {

	do {
		clearScreen();
		cout << tab << "  <------------ ADD CONTACTS :) ------------>\n\n";
		if (users[currentuserindex].contactcount >= maxcontacts)
		{
			cout << tab << "Contact list is full :(\n";
			Sleep(2000);
			return;
		}
		while (true) {
			string tempname;
			string tempphone;
			string tempemail;
			bool isexist = false;
			cout << endl << tab << " Please enter the name :\n";
			cout << tab << "->";
			getline(cin, tempname);

			if (tempname.empty()) {
				cout << tab << " Name can't be empty :( ,  Please try again.\n";
				Sleep(2000);
				clearScreen();
				continue;
			}

			cout << endl << tab << " Please enter the phone :\n";
			cout << tab << "->";
			getline(cin, tempphone);
			bool isValid = true;
			// to ensure that all inputs are numbers only
			for (char c : tempphone) {
				if (!isdigit(c)) { 
					isValid = false;
					break;
				}
			}

			// to ensure the number is valid and 11 digits 
			if (!isValid || tempphone.empty() || tempphone.length() != 11) {
				cout << endl << tab << " Phone must be 11 digits and numbers only :( , Try again.\n";
				Sleep(2000);
				clearScreen();
				continue;
			}
			// to enure that the number is available 
			for (int i = 0;i < users[currentuserindex].contactcount;i++) {
				if (users[currentuserindex].contacts[i].phone == tempphone) {
					cout << tab << " This phone is already associated with another contact :( , Please try a different one.\n";
					Sleep(2000);
					clearScreen();
					isexist = true;
					break;
				}
			}
			if (isexist) {
				continue;
			}
			isexist = false;

			cout << endl << tab << " Please enter the email :\n";
			cout << tab << "->";
			getline(cin, tempemail);
			// to ensure that the email is not empty
			if (tempemail.empty()) {
				cout << tab << " Email can't be empty :( ,  Please try again.\n";
				Sleep(2000);
				clearScreen();
				continue;
			}
			// to ensure that the email is available 
			for (int i = 0;i < users[currentuserindex].contactcount;i++) {
				if (users[currentuserindex].contacts[i].email == tempemail) {
					cout << tab << " This email is already associated with another contact :( , Please try a different one.\n";
					Sleep(2000);
					clearScreen();
					isexist = true;
					break;
				}
			}
			if (isexist) {
				continue;
			}
			// store the data in the array after validation 
			users[currentuserindex].contacts[users[currentuserindex].contactcount].name = tempname;
			users[currentuserindex].contacts[users[currentuserindex].contactcount].phone = tempphone;
			users[currentuserindex].contacts[users[currentuserindex].contactcount].email = tempemail;
			users[currentuserindex].contacts[users[currentuserindex].contactcount].category = getValidCategory();
			// increase categeries counts 
			if (users[currentuserindex].contacts[users[currentuserindex].contactcount].category == "family")
				users[currentuserindex].familycounter++;
			if (users[currentuserindex].contacts[users[currentuserindex].contactcount].category == "friend")
				users[currentuserindex].friendcounter++;
			if (users[currentuserindex].contacts[users[currentuserindex].contactcount].category == "work")
				users[currentuserindex].workcounter++;
			// increase contact count
			users[currentuserindex].contactcount++;
			cout << endl << tab << " contact has been added successfully :)\n";
			cout << tab << " ------------------------------------\n";
			break;
		}

	} while (askTocontinue(" Do you want to add another contact? (y/n)\n "));
	return;
}
void categorizefun() {
	int choice;
	clearScreen();
	cout << tab << "------------ Categorizing Contacts :) ------------\n\n";
	while (true) {

		cout << tab << "choose your option please :)\n\n";
		cout << tab << "1=> Edit the category of a contact.\n";
		cout << tab << "2=> Display all contacts in a specific category.\n";
		cout << tab << "3=> Show the number of contacts in each category.\n";
		cout << tab << "4=> Go back to the previous menu\n ";
		cout << tab << "->";
		cin >> choice;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << tab << "Invalid Input :( ,Please enter a number from 1 to 4.\n\n";
			Sleep(2000);
			clearScreen();
			continue;
		}
		cin.ignore(1000, '\n');
		switch (choice) {
		case 1: {
			string contactName;
			int index;
			string oldcategory;
			do {
				clearScreen();
				while (true) {
					cout << tab << "Enter the name of the contact that you want to categorize : \n\n ";
					cout << tab << "->";
					getline(cin, contactName);
					if (searchbynamefun(contactName, index)) {
						cout << tab << " The contact that you want to categorize : \n";
						printfun(index);
						oldcategory = users[currentuserindex].contacts[index].category;
					}
					else {
						cout << tab << "No contact found with this name :( , please try again.\n";
						continue;
					}
					break;
				}

				string category;
				while (true) {
					cout << tab << "Enter category (family/friend/work) \n";
					cout << tab << "->";
					getline(cin, category);
					category = lowercasefun(category);
					if (category == "family" || category == "friend" || category == "work") {
						users[currentuserindex].contacts[index].category = category;
						editofcounters(oldcategory, index);
						cout << tab << "Contact categorized successfully:)\n";
					}
					else {
						cout << tab << "Invalid category. Please enter family, friend or work :(\n";
						continue;
					}
					break;
				}


			} while (askTocontinue(" Do you want to categorize another contact? (y/n)\n "));
			clearScreen();
			break;
		}
		case 2: {

			int choice2;
			while (true) {
				clearScreen();
				bool isfound = false;
				cout << tab << "Please choose a category to display contacts :)\n";
				cout << tab << "1=> Family\n";
				cout << tab << "2=> Friend\n";
				cout << tab << "3=> Work\n";
				cout << tab << "Enter your choice (1/2/3). :) \n\n";
				cout << tab << "->";
				cin >> choice2;
				if (cin.fail()) {
					cin.clear();
					cin.ignore(1000, '\n');
					cout << tab << "Invalid Input :( ,Please enter a number from 1 to 3.\n\n";
					Sleep(2000);
					continue;
				}
				cin.ignore(1000, '\n');
				switch (choice2) {
				case 1: {
					for (int i = 0;i < users[currentuserindex].contactcount;i++) {
						if (users[currentuserindex].contacts[i].category == "family") {
							printfun(i);
							cout << endl << tab << "--------------------------------------------------\n";
							isfound = true;
						}
					}
					if (!isfound) {

						cout << endl << tab << "There are not contacts categorized under this category.\n";
						cout << tab << "--------------------------------------------------------" << endl;

					}

					break;
				}
				case 2: {
					for (int i = 0;i < users[currentuserindex].contactcount;i++) {
						if (users[currentuserindex].contacts[i].category == "friend") {
							printfun(i);
							cout << endl << tab << "--------------------------------------------------\n";
							isfound = true;
						}
					}
					if (!isfound) {

						cout << endl << tab << "There are not contacts categorized under this category.\n";
						cout << tab << "--------------------------------------------------------" << endl;
					}
					break;
				}
				case 3: {
					for (int i = 0;i < users[currentuserindex].contactcount;i++) {
						if (users[currentuserindex].contacts[i].category == "work") {
							printfun(i);
							cout << endl << tab << "--------------------------------------------------\n";
							isfound = true;
						}
					}
					if (!isfound) {

						cout << endl << tab << "There are not contacts categorized under this category.\n";
						cout << tab << "--------------------------------------------------------" << endl;

					}
					break;
				}
				default: {
					cout << tab << "Invalid choice :( ,please enter a number from 1 to 3.\n ";
					Sleep(2000);
					continue;
				}
				}
				break;
			}
			break;
		}
		case 3: {
			int choice3;
			while (true) {
				clearScreen();
				cout << tab << "Enter your choice (1,2,3). :)\n";
				cout << tab << "1=> Family.\n";
				cout << tab << "2=> Friends.\n";
				cout << tab << "3=> work.\n";
				cout << tab << "->";
				cin >> choice3;
				if (cin.fail()) {
					cin.clear();
					cin.ignore(1000, '\n');
					cout << tab << "Invalid Input :( ,Please enter a number from 1 to 3.\n\n";
					Sleep(2000);
					continue;
				}
				cin.ignore(1000, '\n');
				switch (choice3) {
				case 1: {
					cout << endl << tab << "The number of contacts categorized as family = ";
					cout << users[currentuserindex].familycounter << endl << endl;
					break;
				}
				case 2: {
					cout << endl << tab << "The number of contacts categorized as friends = ";
					cout << users[currentuserindex].friendcounter << endl << endl;
					break;
				}
				case 3: {
					cout << endl << tab << "The number of contacts categorized as work = ";
					cout << users[currentuserindex].workcounter << endl << endl;
					break;
				}
				default: {
					cout << endl << tab << "Invalid choice :( ,Please enter a number from 1 to 3.\n\n";
					Sleep(2000);
					continue;
				}
				}
				break;
			}
			break;
		}
		case 4: {
			return;
			break;
		}
		default: {
			cout << tab << "Invalid choice :( ,Please enter a number from 1 to 4.\n\n";
			Sleep(2000);
			clearScreen();
			continue;
		}
		}
	}
}
void menufun() {
	clearScreen();
	int choice;
	cout << tab << "       <  WELCOME TO YOUR ACCOUNT :) >\n\n";
	while (true) {
		cout << tab << "Main Menu :) \n\n";
		cout << tab << "1==> Add contacts\n" << tab << "2==> Search contacts\n";
		cout << tab << "3==> Edit contacts\n" << tab << "4==> Delete contacts\n";
		cout << tab << "5==> Categorize & Filter contacts\n";
		cout << tab << "6==> Log out\n" << tab << "7==> Exit program\n";
		cout << tab << "------------------------------------------\n";
		cout << tab << "Enter your choice :) ";
		cin >> choice;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << tab << "Invalid Input.Please enter a number from 1 to 7 :(\n\n";
			Sleep(2000);
			clearScreen();
			continue;
		}
		cin.ignore(1000, '\n');
		switch (choice) {
		case 1: {
			addfun();
			clearScreen();
			break;
		}
		case 2: {
			searchfun();
			clearScreen();
			break;
		}
		case 3: {
			editfun();
			clearScreen();
			break;
		}
		case 4: {
			deletefun();
			clearScreen();
			break;
		}
		case 5: {
			categorizefun();
			clearScreen();
			break;
		}
		case 6: {
			cout << tab << "logging out......\n\n";
			Sleep(2000);
			clearScreen();
			currentuserindex = -1;
			return;
		}
		case 7: {
			writeToFile(); // ← نحفظ البيانات قبل الخروج
			cout << endl << tab << "Exiting program and saving data...\n";
			exit(0); // ← نخرج تمامًا من البرنامج
			break;
		}
		default: {
			cout << tab << "Invalid choice please enter a number from 1 to 7 :(";
			Sleep(2000);
			clearScreen();
			break;
		}
		}
	}
}
int main() {
	system("cls");
	readFromFile();
	int choice;
	while (true) {
		clearScreen();
		cout << tab << " 1 ==> SIGN UP (if you don't have an account).\n";
		cout << tab << " 2 ==> SIGN IN (if you have already an account).\n";
		cout << tab << " Enter your choice please (1 to sign up, 2 to sign in). :)\n";
		cout << tab << " ->";
		cin >> choice;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << tab << " Invalid Input :( ,Please enter 1 or 2.\n\n";
			Sleep(2000);
			clearScreen();
			continue;
		}
		cin.ignore(1000, '\n');
		switch (choice) {
		case 1: {
			signupfun();
			if (currentuserindex != -1) {
				menufun();
			}
			break;
		}

		case 2: {
			if (signinfun()) {
				cout << endl << tab << "Login successful as " << users[currentuserindex].username << "! :)\n\n";
				Sleep(2000);
				menufun();
			}
			else {
				cout << tab << " Invalid username or password :(\n";
				Sleep(2000);
			}
			break;
		}
		default: {
			cout << tab << " Invalid choice :( ,please enter 1 or 2 \n\n";
			Sleep(2000);
			break;
		}
		}
	}
	return 0;
}

