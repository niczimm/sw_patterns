#include "Element.H"
#include "Attr.H"
#include "Document.H"
#include "Text.H"
#include "XMLValidator.H"
#include "Node.H"


Element_Impl::Element_Impl(const std::string & tagName, dom::Document * document) : Node_Impl(tagName, dom::Node::ELEMENT_NODE),
  attributes(document)
{
	Node_Impl::document	= document;
}

Element_Impl::~Element_Impl()
{
}

const std::string &	Element_Impl::getAttribute(const std::string & name)
{
	for (dom::NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
	{
		dom::Attr * attr = dynamic_cast<dom::Attr *>(*i.operator->());

		if (attr->getName().compare(name) == 0)
			return attr->getValue();
	}

	static const std::string	empty_string("");
	return empty_string;
}

dom::Attr *		Element_Impl::getAttributeNode(const std::string & name)
{
	for (dom::NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
	{
		dom::Attr * attr = dynamic_cast<dom::Attr *>(*i.operator->());

		if (attr->getName().compare(name) == 0)
			return attr;
	}

	return 0;
}

dom::NodeList *		Element_Impl::getElementsByTagName(const std::string & tagName)
{
	dom::NodeList *	nodeList	= getOwnerDocument()->createNodeList();		// Centralize Node creation

	for (dom::NodeList::iterator i = getChildNodes()->begin(); i != getChildNodes()->end(); i++)
	{
		dom::Element *	element;

		if ((element = dynamic_cast<dom::Element *>(*i.operator->())) && element->getTagName().compare(tagName)==0)
			nodeList->push_back(*i.operator->());
	}

	return nodeList;
}

const std::string &	Element_Impl::getTagName(void)
{
	return getNodeName();
}

bool			Element_Impl::hasAttribute(const std::string & name)
{
	for (dom::NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
	{
		dom::Attr * attr = dynamic_cast<dom::Attr *>(*i.operator->());

		if (attr->getName().compare(name) == 0)
			return true;
	}

	return false;
}

void			Element_Impl::removeAttribute(const std::string & name)
{
	for (dom::NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
	{
		dom::Attr * attr = dynamic_cast<dom::Attr *>(*i.operator->());

		if (attr->getName().compare(name) == 0)
		{
			attributes.erase(i);
			return;
		}
	}
}

dom::Attr *		Element_Impl::removeAttributeNode(dom::Attr * oldAttr)
{
	for (dom::NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
		if (*i.operator->() == oldAttr)
		{
			dom::Attr *	attribute	= (dom::Attr *)i.operator->();
			attributes.erase(i);
			return attribute;
		}

	throw dom::DOMException(dom::DOMException::NOT_FOUND_ERR, "Attribute not found.");
}

void			Element_Impl::setAttribute(const std::string & name, const std::string & value)
{
	for (dom::NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
	{
		dom::Attr * attr = dynamic_cast<dom::Attr *>(*i.operator->());

		if (attr->getName().compare(name) == 0)
		{
			attr->setValue(value);
			return;
		}
	}

	dom::Attr *	attribute;
	attributes.push_back(attribute = getOwnerDocument()->createAttribute(name, value));  // Use Factory Method instead of direct construction
	dynamic_cast<Node_Impl *>(dynamic_cast<Node *>(attribute))->setParent(this);
}

dom::Attr *		Element_Impl::setAttributeNode(dom::Attr * newAttr)
{
	if (newAttr->getOwnerDocument() != getOwnerDocument())
		throw dom::DOMException(dom::DOMException::WRONG_DOCUMENT_ERR, "Attribute not created by this document.");

	if (newAttr->getParentNode() != 0)
		throw dom::DOMException(dom::DOMException::INUSE_ATTRIBUTE_ERR, "Attribute in use by other element.");

	dom::Attr *	oldAttribute	= 0;

	for (dom::NodeList::iterator i = attributes.begin(); i != attributes.end(); i++)
		if (dynamic_cast<dom::Attr *>(*i)->getName().compare(newAttr->getName()) == 0)
		{
			oldAttribute	= (dom::Attr *)i.operator->();
			attributes.erase(i);
			break;
		}

	dynamic_cast<Node_Impl *>(dynamic_cast<Node *>(newAttr))->setParent(this);
	attributes.push_back(newAttr);
	return oldAttribute;
}

void Element_Impl::serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel)
{
	strategy->indent(file, indentationLevel);
	file << "<" << getTagName();

	int	attrCount	= 0;

	for (dom::NamedNodeMap::iterator i = getAttributes()->begin();
		i != getAttributes()->end();
		i++)
	{
		(*i)->serialize(strategy, file, indentationLevel);
		attrCount++;
	}

	if (attrCount > 0)
		strategy->space(file);

	if (getChildNodes()->size() == 0)
	{
		file << "/>";
		strategy->newline(file);
	}
	else
	{
		file << ">";
		strategy->newline(file);
		indentationLevel++;

		for (dom::NodeList::iterator i = getChildNodes()->begin();
			i != getChildNodes()->end();
			i++)
			if (dynamic_cast<dom::Element *>(*i) != 0 || dynamic_cast<dom::Text *>(*i) != 0)
				(*i)->serialize(strategy, file, indentationLevel);

		indentationLevel--;
		strategy->indent(file, indentationLevel);
		file << "</" << getTagName() + ">";
		strategy->newline(file);
	}
	
}

ElementValidator::ElementValidator(Element* elem, XMLValidator* v)
	: wrappedElement(elem), validator(v), Node_Impl("", dom::Node::ELEMENT_NODE), attributes(document) {}
ElementValidator::~ElementValidator() {}

	// virtual void			removeAttribute(const std::string & name);
	// virtual dom::Attr *		removeAttributeNode(dom::Attr * oldAttr);
void ElementValidator::setAttribute(const std::string & name, const std::string & value){
	if (validator->canAddAttribute(wrappedElement, name)) {
		wrappedElement->setAttribute(name, value);
	} else {
		throw std::runtime_error("Invalid attribute");
	}
}
dom::Attr *	ElementValidator::setAttributeNode(dom::Attr * newAttr)
{
	if (validator->canAddAttribute(wrappedElement, newAttr->getName())) {
		return wrappedElement->setAttributeNode(newAttr);
	} else {
		throw std::runtime_error("Invalid attribute");
	}
}

dom::Node* ElementValidator::appendChild(dom::Node* child) {
	// child can be Element or Text for Validation wrapper
	if (dynamic_cast<dom::Element *>(child) != 0) {
		if (validator->canAddElement(wrappedElement, dynamic_cast<dom::Element *>(child)->getTagName())) {
			return wrappedElement->appendChild(child);
		} else {
			throw std::runtime_error("Invalid child element");
		}
	} else if (dynamic_cast<dom::Text *>(child) != 0) {
		if (validator->canAddText(wrappedElement)) {
			return wrappedElement->appendChild(child);
		} else {
			throw std::runtime_error("Invalid child text");
		}
	} else {
		// No validation check for other node types
		return wrappedElement->appendChild(child);
	}
}
