#pragma once
#ifndef ATTR_H
#define ATTR_H

#include <string>

#include "Node.H"

class XMLValidator;

namespace dom
{
	class Document;
	class Element;

	// Factory Method - Product
	class Attr : public virtual Node
	{
	public:
		virtual ~Attr() {}

		virtual const std::string &	getName(void)				= 0;
		virtual const std::string &	getValue(void)				= 0;
		virtual void			setValue(const std::string & value)	= 0;
		virtual Element *		getOwnerElement(void)			= 0;
	};
};

// Factory Method - Concrete Product
// Strategy Pattern - Concrete Strategy
class Attr_Impl : public virtual dom::Attr, Node_Impl
{
protected:
	Attr_Impl(const std::string & tagName, dom::Document * document);
	Attr_Impl(const std::string & tagName, const std::string & value, dom::Document * document);
public:
	friend class Document_Impl;
	friend class Element_Impl;

	virtual ~Attr_Impl();

	virtual const std::string &	getName(void);
	virtual const std::string &	getValue(void);
	virtual void			setValue(const std::string & value);
	virtual dom::Element *		getOwnerElement(void);

	// Algorithm Interface (Strategy pattern)
	virtual void serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel);
};

// Decorator Pattern - Concrete Decorator (Decoding Node)
class AttrValidator : public virtual dom::Attr, public virtual Node_Impl
{
private:
	dom::Attr* wrappedAttribute;
	XMLValidator* validator;

public:
	AttrValidator(dom::Attr* attr, XMLValidator* val);

	virtual ~AttrValidator();

	virtual const std::string &	getName(void) { return wrappedAttribute->getName(); }
	virtual const std::string &	getValue(void) { return wrappedAttribute->getValue(); }
	virtual void			setValue(const std::string & value);
	virtual dom::Element *		getOwnerElement(void) { return wrappedAttribute->getOwnerElement(); }

	// Algorithm Interface (Strategy pattern)
	virtual void serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel) { wrappedAttribute->serialize(strategy, file, indentationLevel); }

};

#endif // ATTR_H
