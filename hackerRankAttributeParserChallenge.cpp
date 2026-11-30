#include <iostream>
#include <string>
#include <stack>
#include <map>
#include <regex>

using namespace std;

int main()
{
    int N, Q;
    cin >> N >> Q;

    map<string, map<string, string>> hrml;
    stack<string> tagStack;

    cin.ignore();

    // Read HRML source code
    for (int i = 0; i < N; i++)
    {
        string line;
        getline(cin, line);

        // Check for closing tag
        if (line[1] == '/')
        {
            tagStack.pop();
            continue;
        }

        // Extract tag name
        size_t start = line.find('<') + 1;
        size_t end = line.find_first_of(" >", start);

        string tag = line.substr(start, end - start);

        // Construct full tag path
        string path;

        if (!tagStack.empty())
        {
            path = tagStack.top() + ".";
        }

        path += tag;

        // Extract attributes
        size_t pos = end;

        while (pos < line.length())
        {
            // Skip spaces
            while (pos < line.length() && line[pos] == ' ')
            {
                pos++;
            }

            if (pos >= line.length() || line[pos] == '>')
            {
                break;
            }

            // Read attribute name
            size_t attrStart = pos;

            while (pos < line.length() && line[pos] != ' ')
            {
                pos++;
            }

            string attribute = line.substr(
                attrStart, pos - attrStart
            );

            // Skip spaces and equals sign
            while (pos < line.length() &&
                   (line[pos] == ' ' || line[pos] == '='))
            {
                pos++;
            }

            // Read quoted value
            if (pos < line.length() && line[pos] == '"')
            {
                pos++;

                size_t valueStart = pos;

                size_t valueEnd = line.find('"', pos);

                string value = line.substr(
                    valueStart, valueEnd - valueStart
                );

                hrml[path][attribute] = value;

                pos = valueEnd + 1;
            }
        }

        // Push current tag path
        tagStack.push(path);
    }

    // Process queries
    for (int i = 0; i < Q; i++)
    {
        string query;
        cin >> query;

        size_t separator = query.find('~');

        string path = query.substr(0, separator);
        string attribute = query.substr(separator + 1);

        if (hrml.count(path) &&
            hrml[path].count(attribute))
        {
            cout << hrml[path][attribute] << '\n';
        }
        else
        {
            cout << "Not Found!" << '\n';
        }
    }

    return 0;
}