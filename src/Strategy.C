#include "Strategy.H"

// Pretty Serialization Strategy Implementation
SerializationPretty::SerializationPretty() {}
SerializationPretty::~SerializationPretty() {}

void SerializationPretty::newline(std::ostream& out)
{
    out << "\n";
}

void SerializationPretty::indent(std::ostream& out, int level)
{
    for (int i = 0; i < level; ++i) {
        out << "\t";
    }
}
void SerializationPretty::space(std::ostream& out)
{
    out << " ";
}

// Minimal Serialization Strategy Implementation
SerializationMinimal::SerializationMinimal() {}
SerializationMinimal::~SerializationMinimal() {}

void SerializationMinimal::newline(std::ostream& out)
{
    // No newlines in minimal serialization
}  
void SerializationMinimal::indent(std::ostream& out, int level)
{
    // No indentation in minimal serialization
}
void SerializationMinimal::space(std::ostream& out)
{
    // No space addition in minimal serialization
}
