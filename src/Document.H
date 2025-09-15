#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>

#include "Node.H"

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
class Document_Impl : public virtual dom::Document, public virtual Node_Impl
{
public:
	Document_Impl(void);

	virtual ~Document_Impl();

	// TODO - would work well with Template Method pattern...?
	virtual dom::Element *	createElement(const std::string & tagName);
	virtual dom::Text *	createTextNode(const std::string & data);
	virtual dom::Attr *	createAttribute(const std::string & name);
	virtual dom::Attr *	createAttribute(const std::string & name, const std::string & value);
	virtual dom::NodeList * createNodeList();
	virtual dom::Element *	getDocumentElement();

	// Algorithm Interface (Strategy pattern)
	virtual void serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel);
};

#endif // DOCUMENT_H
