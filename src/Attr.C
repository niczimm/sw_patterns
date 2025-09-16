#include "Attr.H"
#include "XMLValidator.H"

Attr_Impl::Attr_Impl(const std::string & tagName, dom::Document * document) : Node_Impl(tagName, dom::Node::ATTRIBUTE_NODE)
{
	Node_Impl::document	= document;
}

Attr_Impl::Attr_Impl(const std::string & tagName, const std::string & value, dom::Document * document) :
  Node_Impl(tagName, dom::Node::ATTRIBUTE_NODE)
{
	Node_Impl::document	= document;
	setValue(value);
}

Attr_Impl::~Attr_Impl() {}

const std::string &	Attr_Impl::getName(void)
{
	return Node_Impl::getNodeName();
}

const std::string &	Attr_Impl::getValue(void)
{
	return Node_Impl::getNodeValue();
}

void			Attr_Impl::setValue(const std::string & value)
{
	Node_Impl::setNodeValue(value);
}

dom::Element *		Attr_Impl::getOwnerElement(void)
{
	return dynamic_cast<dom::Element*>(Node_Impl::getParentNode());
}

void Attr_Impl::serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel)
{
	file <<
		" " << getName() << "=\"" << getValue() << "\"";
	
}

AttrValidator::AttrValidator(dom::Attr* attr, XMLValidator* val) : wrappedAttribute(attr), validator(val), Node_Impl("", dom::Node::ATTRIBUTE_NODE) {}
AttrValidator::~AttrValidator() {}

void AttrValidator::AttrValidator::setValue(const std::string & value)
{
	if (validator->canAddText(getOwnerElement()))
	{
		wrappedAttribute->setValue(value);
	}
	else
	{
		throw std::runtime_error("Invalid attribute value");
	}
}
