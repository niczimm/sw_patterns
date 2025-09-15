#ifndef STRATEGY_H
#define STRATEGY_H

#include <string>
#include <fstream>
#include <ios>

#include "Node.H"

// Strategy - Strategy Interface
class SerializationStrategy
{

	public:
		// Algorithm Interface
		virtual void newline(std::ostream& out) = 0;
		virtual void indent(std::ostream& out, int level) = 0;
		virtual void space(std::ostream& out) = 0;
		virtual ~SerializationStrategy() {}
	};

// Strategy - Concrete Strategy
class SerializationPretty : public virtual SerializationStrategy
{
public:
	SerializationPretty(void);

	virtual ~SerializationPretty();

	// Strategy - Algorithm Interface
	// virtual void * serialize(dom::Node * node);
	virtual void newline(std::ostream& out);
	virtual void indent(std::ostream& out, int level);
	virtual void space(std::ostream& out);
};

// Strategy - Concrete Strategy
class SerializationMinimal : public virtual SerializationStrategy
{
public:
	SerializationMinimal(void);

	virtual ~SerializationMinimal();

	// Strategy - Algorithm Interface
	virtual void newline(std::ostream& out);
	virtual void indent(std::ostream& out, int level);
	virtual void space(std::ostream& out);
};

#endif // STRATEGY_H