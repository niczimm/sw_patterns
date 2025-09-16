#include "Document.H"
#include "Element.H"
#include "Text.H"
#include "Attr.H"
#include "NodeList.H"
#include "XMLSerializer.H"
#include "XMLValidator.H"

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


DocumentValidator::DocumentValidator(Document* doc, XMLValidator* val) : wrappedDocument(doc), validator(val), Node_Impl("", dom::Node::DOCUMENT_NODE) {}
DocumentValidator::~DocumentValidator() {}

dom::Element * DocumentValidator::createElement(const std::string & tagName)
{
	// if (wrappedDocument->getDocumentElement() == nullptr) {
    //     // If no root element exists, check if we can add one
        // if (!validator->canRootElement(tagName)) {
        //     throw std::runtime_error("Invalid root element");
        // }
    // }

    // Otherwise, return an element validator wrapper
    return new ElementValidator(wrappedDocument->createElement(tagName), validator);
}

dom::Attr *	DocumentValidator::createAttribute(const std::string & name)
{
	if (wrappedDocument->getDocumentElement() == nullptr)
	{
		printf("No document element exists yet. Cannot add attribute.\n");
		return 0;
	}

	if (validator->canAddAttribute(getDocumentElement(), name))
	{
		return new AttrValidator(wrappedDocument->createAttribute(name), validator);
	}
	else
	{
		printf("Attempted invalid schema operation.");
		return 0;
	}
}

dom::Node* DocumentValidator::appendChild(dom::Node* child) {
	if (wrappedDocument->getDocumentElement() == nullptr) {
		// If no root element exists, check if we can add one
		dom::Element* elem = dynamic_cast<dom::Element*>(child);
		if (elem && !validator->canRootElement(elem->getTagName())) {
			throw std::runtime_error("Invalid root element");
		}
	} 
	return wrappedDocument->appendChild(child);
}