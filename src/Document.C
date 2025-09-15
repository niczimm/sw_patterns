#include "Document.H"
#include "Element.H"
#include "Text.H"
#include "Attr.H"
#include "NodeList.H"
#include "XMLSerializer.H"

Document_Impl::Document_Impl(void) : Node_Impl("", dom::Node::DOCUMENT_NODE)
{
	Node_Impl::document	= this;
}

Document_Impl::~Document_Impl() {}

dom::Element *	Document_Impl::createElement(const std::string & tagName)
{
	return new Element_Impl(tagName, this);
}

dom::Text *	Document_Impl::createTextNode(const std::string & data)
{
	return new Text_Impl(data, this);
}

dom::Attr *	Document_Impl::createAttribute(const std::string & name)
{
	return new Attr_Impl(name, this);
}

dom::Attr *	Document_Impl::createAttribute(const std::string & name, const std::string & value)
{
	return new Attr_Impl(name, value, this);
}

dom::NodeList *	Document_Impl::createNodeList()
{
	return new dom::NodeList();
}


dom::Element * Document_Impl::getDocumentElement()
{
	for (dom::NodeList::iterator i = getChildNodes()->begin(); i != getChildNodes()->end(); i++)
		if (dynamic_cast<dom::Element *>(*i.operator->()) != 0)
			return dynamic_cast<dom::Element *>(*i.operator->());

	return 0;
}

void Document_Impl::serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel)
{
	file << "<? xml version=\"1.0\" encoding=\"UTF-8\"?>";
	strategy->newline(file);
	getDocumentElement()->serialize(strategy, file, indentationLevel);
}
