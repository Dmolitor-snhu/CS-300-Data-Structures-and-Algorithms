//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Dustin Molitor
// Course      : CS 300 Data Structures and Algorithms, Southern New Hampshire University
// Date        : December 12, 2026
// Description : ABCU Advising Assistance Program (Project Two).
//               A command-line course planner for the ABCU Computer Science
//               department. It reads the course data file that the advisor
//               names, validates every line, stores one Course object per line
//               in a hash table (the structure recommended in Project One [1]),
//               and lets the advisor:
//                 1. Load the course data into the hash table
//                 2. Print every course in alphanumeric order
//                 3. Print one course's title and its prerequisites
//                 9. Exit
//               The program is a single file and uses only the C++ standard
//               library: no CSVParser or other header files are needed.
//
// Note on the sample output [2]:
//               The menu text, prompts, and messages match the sample. The
//               sorted course list differs in one place on purpose: the
//               sample lists CSCI301 before CSCI300, but alphanumeric order
//               from lowest to highest puts CSCI300 first (the characters
//               match up to the last digit, and '0' < '1'). This program
//               prints the correct order, as the directions require. Option 3
//               prints the sample's "Prerequisites: CSCI301, CSCI350" line and
//               then each prerequisite's number and title, because the
//               directions ask for the prerequisite titles as well.
//
// Build       : Any C++11 (or newer) compiler, for example
//                 g++ -std=c++11 -Wall -Wextra -o ProjectTwo ProjectTwo.cpp
//               In Eclipse CDT: File > New > C++ Project > Empty Project, add
//               this file, then Project > Build Project and Run.
//
//----------------------------------------------------------------------------
// REFERENCES (cited inline in the comments below as [n])
//----------------------------------------------------------------------------
// [1]  Molitor, D. (2026). CS 300 Project One: Pseudocode and runtime analysis
//      [Unpublished course assignment]. Southern New Hampshire University.
//      (Course object, splitLine, seven format checks, loadCourses,
//      validatePrerequisites, hash table, searchCourse, printAllCourses,
//      quickSort/partition, and menu pseudocode; hash table recommendation.)
// [2]  Southern New Hampshire University. (n.d.). CS 300 Project Two sample
//      program output [Course document]. (Menu wording and output format.)
// [3]  Southern New Hampshire University. (n.d.). CS 300
//      ABCU_Advising_Program_Input.csv [Data file]. (Every line is padded to
//      four columns with trailing commas and ends with CR LF.)
// [4]  Southern New Hampshire University. (n.d.). CS 300 Hash Table
//      assignment student files: HashTable.cpp [Starter code]. (Vector of
//      bucket Nodes, UINT_MAX marks an empty bucket, chaining on collision.)
// [5]  Southern New Hampshire University. (n.d.). CS 300 Vector Sorting
//      assignment student files: VectorSorting.cpp [Starter code].
//      (quickSort and partition with a middle-element pivot.)
// [6]  Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022).
//      Introduction to algorithms (4th ed.). MIT Press. (Chapter 7:
//      quicksort and Hoare's partition scheme; hash tables with chaining.)
// [7]  Bloch, J. (2018). Effective Java (3rd ed.). Addison-Wesley. Item 11.
//      (Combining characters with the odd prime multiplier 31.)
// [8]  Shafranovich, Y. (2005). Common format and MIME type for
//      comma-separated values (CSV) files (RFC 4180). IETF.
//      https://www.rfc-editor.org/rfc/rfc4180
// [9]  Yergeau, F. (2003). UTF-8, a transformation format of ISO 10646
//      (RFC 3629), Section 6: byte order mark. IETF.
//      https://www.rfc-editor.org/rfc/rfc3629
// [10] cppreference.com. (n.d.). std::getline.
//      https://en.cppreference.com/w/cpp/string/basic_string/getline
// [11] cppreference.com. (n.d.). std::basic_ifstream.
//      https://en.cppreference.com/w/cpp/io/basic_ifstream
// [12] cppreference.com. (n.d.). std::toupper and std::isspace (<cctype>);
//      the argument must be representable as unsigned char.
//      https://en.cppreference.com/w/cpp/string/byte/toupper
// [13] cppreference.com. (n.d.). The rule of three/five/zero.
//      https://en.cppreference.com/w/cpp/language/rule_of_three
// [14] cppreference.com. (n.d.). std::vector.
//      https://en.cppreference.com/w/cpp/container/vector
//============================================================================

#include <cctype>     // std::isspace, std::isdigit, std::toupper [12]
#include <climits>    // UINT_MAX marks an empty bucket [4]
#include <cstddef>    // std::size_t
#include <fstream>    // std::ifstream for reading the course file [11]
#include <iostream>   // std::cin, std::cout
#include <string>     // std::string, std::getline [10]
#include <utility>    // std::swap
#include <vector>     // std::vector for buckets, tokens, and sorting [14]

using namespace std;

//============================================================================
// Program-wide constants
//============================================================================

// Number of hash table buckets. 179 is prime, so course numbers spread evenly
// across the buckets, and it leaves room for the catalog to grow [1].
const unsigned int DEFAULT_TABLE_SIZE = 179;

// Multiplier used by the hash function to combine characters [7].
const unsigned int HASH_MULTIPLIER = 31;

// Field delimiter in the course data file [3].
const char FIELD_DELIMITER = ',';

// File loaded when the advisor presses Enter without typing a file name.
// This is the name of the data file supplied with the assignment [3].
const string DEFAULT_FILE_NAME = "CS 300 ABCU_Advising_Program_Input.csv";

//============================================================================
// String helper functions
//============================================================================

/**
 * Remove leading and trailing whitespace (spaces, tabs, CR, LF).
 * Each character is cast to unsigned char before std::isspace, because
 * passing a negative char to a <cctype> function is undefined behavior [12].
 *
 * @param text the string to trim
 * @return a copy of text without surrounding whitespace
 */
string trim(const string& text) {
    size_t first = 0;
    size_t last = text.size();

    while (first < last && isspace(static_cast<unsigned char>(text[first]))) {
        ++first;                               // skip leading whitespace
    }
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) {
        --last;                                // skip trailing whitespace
    }
    return text.substr(first, last - first);
}

/**
 * Convert a string to uppercase so course numbers compare the same way no
 * matter how the advisor types them ("csci400" finds "CSCI400") [1], [12].
 *
 * @param text the string to convert
 * @return an uppercase copy of text
 */
string toUpperCase(const string& text) {
    string result = text;
    for (size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

/**
 * Check whether a string is a whole number made only of the digits 0-9.
 * The menu uses this before converting input, so typing a letter never puts
 * std::cin into a failed state that would repeat the menu forever [1].
 *
 * @param text the string to test (already trimmed)
 * @return true if text is not empty and every character is a digit
 */
bool isWholeNumber(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    return true;
}

/**
 * Remove one pair of surrounding double quotes. Windows "Copy as path" puts
 * quotes around a file path, so a pasted path still opens correctly.
 *
 * @param text the string to clean (already trimmed)
 * @return text without one pair of matching outer quotes
 */
string stripSurroundingQuotes(const string& text) {
    if (text.size() >= 2 && text[0] == '"' && text[text.size() - 1] == '"') {
        return text.substr(1, text.size() - 2);
    }
    return text;
}

/**
 * Split one line of the course file into its comma-separated values and
 * trim each value. Empty values are KEPT rather than dropped, so the loader
 * can tell padding at the end of a line from a missing value in the middle
 * of a line [1]. A value wrapped in double quotes may contain commas, and a
 * doubled quote ("") inside quotes stands for one quote character, as in the
 * CSV standard [8]; this lets the program read a file re-saved by Excel.
 *
 * @param line      one line from the file (carriage return already removed)
 * @param delimiter the character that separates values (a comma)
 * @return the values on the line, in order, each trimmed
 */
vector<string> splitLine(const string& line, char delimiter) {
    vector<string> tokens;
    string current;
    bool insideQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];

        if (c == '"') {
            if (insideQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                current += '"';                // "" inside quotes is one quote [8]
                ++i;
            } else {
                insideQuotes = !insideQuotes;  // opening or closing quote [8]
            }
        } else if (c == delimiter && !insideQuotes) {
            tokens.push_back(trim(current));   // end of one value [1]
            current.clear();
        } else {
            current += c;
        }
    }
    tokens.push_back(trim(current));           // the last value on the line [1]
    return tokens;
}

//============================================================================
// Course object
//============================================================================

/**
 * One Course object holds the data from exactly one line of the file [1]:
 * the first value is the course number, the second is the course title, and
 * every remaining value is the course number of a prerequisite. A course
 * can have zero, one, or more prerequisites.
 */
struct Course {
    string courseNumber;              // value 1, e.g. "CSCI300"
    string courseTitle;               // value 2, e.g. "Introduction to Algorithms"
    vector<string> prerequisites;     // values 3 to N; may be empty
};

//============================================================================
// Hash table of courses (separate chaining)
//============================================================================

/**
 * A hash table keyed by course number, as designed in Project One [1].
 * It is a vector of bucket Nodes; a bucket whose key is UINT_MAX is empty.
 * When two course numbers hash to the same bucket (a collision), the new
 * course is chained onto the end of that bucket as a linked list [4], [6].
 * Search, Contains, and Insert therefore run in O(1) time on average.
 */
class HashTable {

private:
    /**
     * One node in a bucket's chain. The first node of each bucket lives
     * inside the vector itself; later nodes are allocated with new [4].
     */
    struct Node {
        Course course;
        unsigned int key;             // UINT_MAX marks an empty bucket [4]
        Node* next;                   // next course in the same bucket

        // Default constructor: an empty bucket
        Node() : key(UINT_MAX), next(nullptr) {}

        // Constructor for a chained node holding a course
        Node(const Course& aCourse, unsigned int aKey)
            : course(aCourse), key(aKey), next(nullptr) {}
    };

    vector<Node> nodes;               // the buckets [4], [14]
    unsigned int tableSize;           // number of buckets
    unsigned int courseCount;         // number of courses stored

    unsigned int hash(const string& courseNumber) const;

public:
    HashTable();
    explicit HashTable(unsigned int size);
    ~HashTable();

    // The table owns the chained nodes it allocates, so copying is disabled.
    // A copy would share those nodes and delete them twice [13].
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void Insert(const Course& course);
    Course Search(const string& courseNumber) const;
    bool Contains(const string& courseNumber) const;
    vector<Course> GetAllCourses() const;
    void Clear();
    unsigned int Size() const;
};

/**
 * Default constructor: create a table with DEFAULT_TABLE_SIZE empty buckets.
 */
HashTable::HashTable() : tableSize(DEFAULT_TABLE_SIZE), courseCount(0) {
    nodes.resize(tableSize);          // every bucket starts empty [1], [4]
}

/**
 * Constructor with a chosen number of buckets. A size of 0 would make the
 * hash function divide by zero, so it falls back to the default size.
 *
 * @param size number of buckets to create
 */
HashTable::HashTable(unsigned int size)
    : tableSize(size == 0 ? DEFAULT_TABLE_SIZE : size), courseCount(0) {
    nodes.resize(tableSize);
}

/**
 * Destructor: free every chained node so the program does not leak memory.
 */
HashTable::~HashTable() {
    Clear();
}

/**
 * Hash a course number to a bucket index. Course numbers contain letters, so
 * every character is combined into one number with the multiplier 31, and
 * the remainder after dividing by the table size is taken at each step [1],
 * [7]. Taking the remainder at each step keeps hashValue below tableSize, so
 * the multiplication can never overflow. The result is always 0 to
 * tableSize - 1. With the ABCU data the eight courses land in eight
 * different buckets (6, 36, 37, 55, 102, 144, 168, 169) [1].
 *
 * @param courseNumber the key to hash
 * @return a bucket index from 0 to tableSize - 1
 */
unsigned int HashTable::hash(const string& courseNumber) const {
    unsigned int hashValue = 0;
    for (size_t i = 0; i < courseNumber.size(); ++i) {
        hashValue = (hashValue * HASH_MULTIPLIER
                     + static_cast<unsigned char>(courseNumber[i])) % tableSize;
    }
    return hashValue;
}

/**
 * Store a course in its bucket, or chain it behind the courses already in
 * that bucket [1], [4]. loadCourses checks for duplicates before calling
 * Insert, so a course number is never stored twice.
 *
 * @param course the course to store
 */
void HashTable::Insert(const Course& course) {
    unsigned int key = hash(course.courseNumber);
    Node* node = &nodes.at(key);

    if (node->key == UINT_MAX) {               // bucket is empty [4]
        node->key = key;
        node->course = course;
        node->next = nullptr;
    } else {                                   // collision: chain the course [6]
        while (node->next != nullptr) {
            node = node->next;
        }
        node->next = new Node(course, key);
    }
    ++courseCount;
}

/**
 * Find a course by course number. Only the one bucket the course number
 * hashes to is searched [1]. An empty Course (blank courseNumber) is
 * returned when the course is not in the table, so callers never receive a
 * null pointer.
 *
 * @param courseNumber the course number to find (uppercase)
 * @return the matching Course, or an empty Course if not found
 */
Course HashTable::Search(const string& courseNumber) const {
    const Node* node = &nodes.at(hash(courseNumber));

    if (node->key == UINT_MAX) {
        return Course();                       // bucket is empty [1]
    }
    while (node != nullptr) {                  // check the head, then the chain
        if (node->course.courseNumber == courseNumber) {
            return node->course;
        }
        node = node->next;
    }
    return Course();                           // not in this bucket [1]
}

/**
 * Answer yes or no: is this course number in the table? [1]
 *
 * @param courseNumber the course number to look for (uppercase)
 * @return true if the course is stored in the table
 */
bool HashTable::Contains(const string& courseNumber) const {
    return !Search(courseNumber).courseNumber.empty();
}

/**
 * Copy every stored course into a vector so the catalog can be validated
 * and sorted. The courses come out in bucket order, not sorted order [1].
 *
 * @return a vector holding a copy of every course in the table
 */
vector<Course> HashTable::GetAllCourses() const {
    vector<Course> allCourses;
    allCourses.reserve(courseCount);

    for (size_t i = 0; i < nodes.size(); ++i) {
        if (nodes[i].key != UINT_MAX) {        // skip empty buckets
            const Node* node = &nodes[i];
            while (node != nullptr) {
                allCourses.push_back(node->course);
                node = node->next;
            }
        }
    }
    return allCourses;
}

/**
 * Empty the table: delete every chained node and reset every bucket to an
 * empty Node. Used before loading a new file and when a file fails
 * validation, so two catalogs are never mixed [1].
 */
void HashTable::Clear() {
    for (size_t i = 0; i < nodes.size(); ++i) {
        Node* chained = nodes[i].next;
        while (chained != nullptr) {           // delete the chain behind the head
            Node* nextNode = chained->next;
            delete chained;
            chained = nextNode;
        }
        nodes[i] = Node();                     // key = UINT_MAX, next = nullptr
    }
    courseCount = 0;
}

/**
 * @return the number of courses stored in the table
 */
unsigned int HashTable::Size() const {
    return courseCount;
}

//============================================================================
// Loading and validating the course data file
//============================================================================

/**
 * Format check 7: every prerequisite must be a course that has its own line
 * in the file [1]. This runs after the whole file has been read, because a
 * prerequisite may appear in the file before its own line (in the ABCU file,
 * CSCI300 lists CSCI200 several lines before CSCI200 appears [3]).
 *
 * @param courses the hash table filled by loadCourses
 * @return true if every prerequisite exists as a course
 */
bool validatePrerequisites(const HashTable& courses) {
    bool allValid = true;
    vector<Course> allCourses = courses.GetAllCourses();

    for (size_t i = 0; i < allCourses.size(); ++i) {
        const Course& course = allCourses[i];
        for (size_t j = 0; j < course.prerequisites.size(); ++j) {
            const string& prereqNumber = course.prerequisites[j];
            if (!courses.Contains(prereqNumber)) {
                cout << "Format error: prerequisite " << prereqNumber
                     << " for " << course.courseNumber
                     << " is not a course in the file." << endl;
                allValid = false;
            }
        }
    }
    return allValid;
}

/**
 * Open the course data file, read it one line at a time, check every line
 * for format errors, create one Course object per line, and store it in the
 * hash table [1]. None of the format checks skips a bad line quietly: every
 * error is printed with its line number, and the loop keeps reading so all
 * errors in the file are reported at once. If any check fails, the table is
 * cleared and nothing is loaded, so advisors never work from a partial
 * catalog [1].
 *
 * The seven format checks from Project One [1]:
 *   1. A blank line between records is a malformed record.
 *   2. Every line needs a course number and a title, neither empty.
 *   3. A course number may appear only once in the file.
 *   4. A prerequisite field may not be empty. Refinement for Project Two:
 *      empty fields at the END of a line are column padding, not missing
 *      data. The official ABCU file pads every line to four columns with
 *      trailing commas, e.g. "MATH201,Discrete Mathematics,," [3], so the
 *      padding is ignored. An empty field FOLLOWED by a value, such as
 *      "CSCI300,Introduction to Algorithms,,MATH201", is still an error.
 *   5. A course may not list itself as a prerequisite.
 *   6. The file must contain at least one course.
 *   7. Every prerequisite must exist as a course (validatePrerequisites).
 * Blank lines at the very end of the file are ignored for the same reason
 * as trailing commas: they hold no record.
 *
 * @param fileName the path of the course data file
 * @param courses  the hash table to fill (cleared first by the caller)
 * @return true if the whole file passed validation and was loaded
 */
bool loadCourses(const string& fileName, HashTable& courses) {
    ifstream inputFile(fileName.c_str());      // open for reading [11]
    if (!inputFile.is_open()) {
        cout << "Error: could not open file \"" << fileName << "\"." << endl;
        cout << "Check the file name and that the file is in the program's"
             << " working folder, or enter the full path." << endl;
        return false;
    }

    bool fileIsValid = true;
    int lineNumber = 0;
    vector<int> pendingBlankLines;             // blank lines not yet followed by a record
    string line;

    while (getline(inputFile, line)) {         // read one line at a time [10]
        ++lineNumber;

        // Windows files end each line with CR LF; getline removes only the
        // LF, so remove the CR that is left behind [1], [3].
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }

        // A file saved as "UTF-8 with BOM" (Excel, Notepad) starts with the
        // bytes EF BB BF. Remove them so the first course number is clean [9].
        if (lineNumber == 1 && line.size() >= 3
                && static_cast<unsigned char>(line[0]) == 0xEF
                && static_cast<unsigned char>(line[1]) == 0xBB
                && static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }

        // Format check 1: a blank line is held until we know whether a record
        // follows it. Blank lines between records are errors; blank lines at
        // the end of the file are not records and are ignored.
        if (trim(line).empty()) {
            pendingBlankLines.push_back(lineNumber);
            continue;
        }
        for (size_t i = 0; i < pendingBlankLines.size(); ++i) {
            cout << "Format error on line " << pendingBlankLines[i]
                 << ": line is blank." << endl;
            fileIsValid = false;
        }
        pendingBlankLines.clear();

        vector<string> tokens = splitLine(line, FIELD_DELIMITER);

        // Remove trailing empty fields: column padding written by spreadsheet
        // programs, as in the official ABCU file (refinement of check 4) [3].
        while (tokens.size() > 2 && tokens.back().empty()) {
            tokens.pop_back();
        }

        // Format check 2: at least two values, a course number and a title [1]
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Format error on line " << lineNumber
                 << ": each course needs a course number and a title." << endl;
            fileIsValid = false;
            continue;                          // no course can be built
        }

        string courseNumber = toUpperCase(tokens[0]);

        // Format check 3: a course number may only appear once [1]
        if (courses.Contains(courseNumber)) {
            cout << "Format error on line " << lineNumber
                 << ": duplicate course number " << courseNumber << "." << endl;
            fileIsValid = false;
            continue;                          // keep the first copy for checking
        }

        // Create one Course object from this line [1]
        Course course;
        course.courseNumber = courseNumber;
        course.courseTitle = tokens[1];

        for (size_t i = 2; i < tokens.size(); ++i) {
            string prereqNumber = toUpperCase(tokens[i]);

            if (prereqNumber.empty()) {
                // Format check 4: an empty field followed by a value [1]
                cout << "Format error on line " << lineNumber
                     << ": empty prerequisite field before another value." << endl;
                fileIsValid = false;
            } else if (prereqNumber == courseNumber) {
                // Format check 5: a course cannot require itself [1]
                cout << "Format error on line " << lineNumber << ": "
                     << courseNumber << " lists itself as a prerequisite." << endl;
                fileIsValid = false;
            } else {
                course.prerequisites.push_back(prereqNumber);
            }
        }

        courses.Insert(course);                // store in the hash table [1]
    }
    inputFile.close();

    // Format check 6: the file must contain at least one course [1]
    if (courses.Size() == 0 && fileIsValid) {
        cout << "Format error: the file contains no courses." << endl;
        fileIsValid = false;
    }

    // Format check 7: every prerequisite must exist as a course [1]
    if (!validatePrerequisites(courses)) {
        fileIsValid = false;
    }

    // Reject the whole catalog if any check failed [1]
    if (!fileIsValid) {
        cout << "The course file is invalid. No courses were loaded." << endl;
        courses.Clear();
        return false;
    }
    return true;
}

//============================================================================
// Sorting: quicksort with a middle-element pivot
//============================================================================

/**
 * Partition courses[begin..end] around the course number of the middle
 * element, using Hoare's scheme [5], [6]. Courses with smaller course numbers
 * end up in the low part and larger ones in the high part. The middle pivot
 * keeps an already sorted list (option 2 chosen twice) out of quicksort's
 * O(n^2) worst case [1].
 *
 * @param courses the vector being sorted
 * @param begin   first index of the range
 * @param end     last index of the range
 * @return the last index of the low partition
 */
int partition(vector<Course>& courses, int begin, int end) {
    int low = begin;
    int high = end;
    int middlePoint = low + (high - low) / 2;  // avoids overflow of (low + high)
    string pivot = courses[middlePoint].courseNumber;
    bool done = false;

    while (!done) {
        while (courses[low].courseNumber < pivot) {
            ++low;                             // already on the correct side
        }
        while (pivot < courses[high].courseNumber) {
            --high;                            // already on the correct side
        }
        if (low >= high) {
            done = true;                       // partition finished
        } else {
            swap(courses[low], courses[high]); // both on the wrong side: swap
            ++low;
            --high;
        }
    }
    return high;
}

/**
 * Sort courses[begin..end] by course number from lowest to highest with
 * quicksort, O(n log n) on average [1], [5], [6]. std::string compares
 * character by character, so "CSCI100" < "CSCI101" < "MATH201": the
 * ordering is alphanumeric.
 *
 * @param courses the vector to sort
 * @param begin   first index of the range
 * @param end     last index of the range
 */
void quickSort(vector<Course>& courses, int begin, int end) {
    if (begin >= end) {
        return;                                // 0 or 1 courses: already sorted
    }
    int mid = partition(courses, begin, end);
    quickSort(courses, begin, mid);            // sort the low partition
    quickSort(courses, mid + 1, end);          // sort the high partition
}

//============================================================================
// Menu options 2 and 3
//============================================================================

/**
 * Option 2: print every course in alphanumeric order. A hash table keeps no
 * order, so the courses are copied into a vector, the copy is sorted with
 * quickSort, and the sorted copy is printed. The table itself is never
 * rearranged, because moving a course would break its link to its bucket [1].
 * Output for the ABCU file: CSCI100, CSCI101, CSCI200, CSCI300, CSCI301,
 * CSCI350, CSCI400, MATH201. (The sample output [2] shows CSCI301 before
 * CSCI300; that is out of order, so it is not copied here.)
 *
 * @param courses the loaded hash table
 */
void printAllCourses(const HashTable& courses) {
    vector<Course> allCourses = courses.GetAllCourses();  // unordered copy [1]

    if (allCourses.empty()) {
        cout << "There are no courses to print." << endl;
        return;
    }

    quickSort(allCourses, 0, static_cast<int>(allCourses.size()) - 1);

    cout << "Here is a sample schedule:" << endl;          // wording from [2]
    cout << endl;
    for (size_t i = 0; i < allCourses.size(); ++i) {
        cout << allCourses[i].courseNumber << ", "
             << allCourses[i].courseTitle << endl;
    }
}

/**
 * Option 3: print one course's number and title, then its prerequisites.
 * The first prerequisite line matches the sample output [2]
 * ("Prerequisites: CSCI301, CSCI350"); each prerequisite's number and title
 * is then listed below it, as the assignment directions require. The course
 * number the advisor typed is trimmed and uppercased first, so "csci400"
 * finds CSCI400 [1].
 *
 * @param courses      the loaded hash table
 * @param courseNumber the course number the advisor typed
 */
void searchCourse(const HashTable& courses, const string& courseNumber) {
    string key = toUpperCase(trim(courseNumber));

    if (key.empty()) {
        cout << "No course number was entered." << endl;
        return;
    }

    Course course = courses.Search(key);       // one hash lookup [1]
    if (course.courseNumber.empty()) {
        cout << "Course " << key << " was not found. Choose option 2 to see"
             << " every course number." << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.courseTitle << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    // Line 1: the prerequisite numbers, as in the sample output [2]
    cout << "Prerequisites: ";
    for (size_t i = 0; i < course.prerequisites.size(); ++i) {
        if (i > 0) {
            cout << ", ";
        }
        cout << course.prerequisites[i];
    }
    cout << endl;

    // Then each prerequisite's number and title (one lookup each) [1]
    for (size_t i = 0; i < course.prerequisites.size(); ++i) {
        Course prereq = courses.Search(course.prerequisites[i]);
        cout << "  " << course.prerequisites[i] << ", "
             << (prereq.courseNumber.empty() ? "(title not found)"
                                             : prereq.courseTitle)
             << endl;
    }
}

//============================================================================
// Menu
//============================================================================

/**
 * Print the menu exactly as it appears in the sample output [2].
 */
void displayMenu() {
    cout << "  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? " << flush;  // flush so the prompt shows in Eclipse's console
}

/**
 * Read one full line from standard input. Reading whole lines (instead of
 * cin >> choice) means a bad entry can never leave std::cin in a failed
 * state or leave extra characters behind for the next prompt [1], [10].
 *
 * @param input receives the line that was read
 * @return false if input has ended (end of file / Ctrl+Z / Ctrl+D)
 */
bool readLine(string& input) {
    if (!getline(cin, input)) {
        return false;
    }
    return true;
}

/**
 * Main: create the hash table and run the menu until the advisor chooses 9.
 * Options 2 and 3 refuse to run until a file has loaded successfully, and
 * any entry that is not one of the listed options prints an error message
 * instead of ending the program [1], [2].
 */
int main() {
    HashTable courses;                 // the data structure chosen in Project One [1]
    bool dataLoaded = false;           // true only after a file passes every check
    bool running = true;
    string input;

    cout << "Welcome to the course planner." << endl;
    cout << endl;

    while (running) {
        displayMenu();

        if (!readLine(input)) {        // input ended: exit cleanly instead of looping
            cout << endl;
            cout << "Thank you for using the course planner!" << endl;
            break;
        }

        string choiceText = trim(input);

        // Validate before converting: only a whole number of 1-2 digits can
        // be a menu option, so long digit strings cannot overflow an int [1].
        if (choiceText.empty()) {
            cout << "Please enter a menu option (1, 2, 3, or 9)." << endl;
            cout << endl;
            continue;
        }
        if (!isWholeNumber(choiceText) || choiceText.size() > 2) {
            cout << choiceText << " is not a valid option." << endl;  // wording from [2]
            cout << endl;
            continue;
        }

        int choice = 0;
        for (size_t i = 0; i < choiceText.size(); ++i) {
            choice = choice * 10 + (choiceText[i] - '0');  // safe: at most 2 digits
        }

        switch (choice) {

        case 1: {                      // load the file into the hash table
            cout << "Enter the course data file name (press Enter for \""
                 << DEFAULT_FILE_NAME << "\"): " << flush;
            string fileName;
            if (!readLine(fileName)) {
                running = false;       // input ended while asking for a file name
                break;
            }
            fileName = stripSurroundingQuotes(trim(fileName));
            if (fileName.empty()) {
                fileName = DEFAULT_FILE_NAME;
            }

            courses.Clear();           // replace any earlier load [1]
            dataLoaded = loadCourses(fileName, courses);
            if (dataLoaded) {
                cout << courses.Size() << " courses loaded from \""
                     << fileName << "\"." << endl;
            }
            break;
        }

        case 2:                        // print the sorted course list
            if (!dataLoaded) {
                cout << "Please load the course data first (option 1)." << endl;
            } else {
                printAllCourses(courses);
            }
            break;

        case 3: {                      // print one course and its prerequisites
            if (!dataLoaded) {
                cout << "Please load the course data first (option 1)." << endl;
                break;
            }
            cout << "What course do you want to know about? " << flush;  // wording from [2]
            string courseNumber;
            if (!readLine(courseNumber)) {
                running = false;
                break;
            }
            searchCourse(courses, courseNumber);
            break;
        }

        case 9:                        // exit
            cout << "Thank you for using the course planner!" << endl;  // wording from [2]
            running = false;
            break;

        default:                       // a number that is not on the menu
            cout << choiceText << " is not a valid option." << endl;    // wording from [2]
            break;
        }

        if (running) {
            cout << endl;              // blank line before the menu, as in [2]
        } else if (choice != 9) {
            cout << endl << "Thank you for using the course planner!" << endl;
        }
    }

    return 0;
}
