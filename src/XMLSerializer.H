#include <string>
#include <fstream>
#include <ios>

#include "Node.H"
#include "Strategy.H"

// Strategy Pattern - Context
class XMLSerializer
{
private:
	std::fstream		file;
	int			indentationLevel;
	SerializationStrategy *		strategy;

public:
	XMLSerializer(SerializationStrategy * s, const std::string & filename) : strategy(s), indentationLevel(0), file(filename.c_str(), std::ios_base::out)	{}
	~XMLSerializer() {}

	// Strategy - Context interface to Node (Strategy pattern) and Serialization (Strategy pattern)
	void serialize(dom::Node* node) {
        node->serialize(strategy, file, indentationLevel);
		file.flush();
    }
};
