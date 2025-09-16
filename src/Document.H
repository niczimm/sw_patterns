# pragma once
#include <string>
#include "Node.H"

class XMLValidator;

namespace dom
{
	class Element;
	class Text;
	class Attr;
	class NodeList;

	// Factory Method - Creator
	class Document : public virtual Node
	{
	public:
		// Factory Methods
		virtual Element *	createElement(const std::string & tagName)	= 0;
		virtual Text *		createTextNode(const std::string & data)	= 0;
		virtual Attr *		createAttribute(const std::string & name)	= 0;
		virtual Attr *		createAttribute(const std::string & name, const std::string & value)	= 0;
		virtual NodeList * 	createNodeList() = 0;

		// Other methods
		virtual Element *	getDocumentElement()				= 0;
	};
};

// Factory Method - Concrete Creator
// Strategy Pattern - Concrete Strategy
// Decorator Pattern - Concrete Component
class Document_Impl : public virtual dom::Document, public virtual Node_Impl
{
public:
	Document_Impl(void);

	virtual ~Document_Impl();

	// TODO - would work well with Template Method pattern... or could have parameterized
	virtual dom::Element *	createElement(const std::string & tagName);
	virtual dom::Text *	createTextNode(const std::string & data);
	virtual dom::Attr *	createAttribute(const std::string & name);
	virtual dom::Attr *	createAttribute(const std::string & name, const std::string & value);
	virtual dom::NodeList * createNodeList();
	virtual dom::Element *	getDocumentElement();

	// Algorithm Interface (Strategy pattern)
	virtual void serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel);
};

// Decorator Pattern - Concrete Decorator (Decoding Node)
class DocumentValidator : public virtual dom::Document, public virtual Node_Impl
{
private:
	dom::Document* wrappedDocument;
	XMLValidator* validator;

public:
	DocumentValidator(dom::Document* doc, XMLValidator* val);

	virtual ~DocumentValidator();

	virtual dom::Element *	createElement(const std::string & tagName);
	virtual dom::Text *	createTextNode(const std::string & data) { return wrappedDocument->createTextNode(data); }	// No TextValidator functionality needed yet
	virtual dom::Attr *	createAttribute(const std::string & name);
	virtual dom::Attr *	createAttribute(const std::string & name, const std::string & value) { return wrappedDocument->createAttribute(name, value); }
	virtual dom::NodeList * createNodeList() { return wrappedDocument->createNodeList(); }
	virtual dom::Element *	getDocumentElement() { return wrappedDocument->getDocumentElement(); }

	virtual dom::Node* appendChild(dom::Node* newChild) override;

	// Algorithm Interface (Strategy pattern)
	virtual void serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel) { wrappedDocument->serialize(strategy, file, indentationLevel); }

};

