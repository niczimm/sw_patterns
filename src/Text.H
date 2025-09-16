#ifndef TEXT_H
#define TEXT_H

#include <string>

#include "Node.H"

class XMLValidator;

namespace dom
{
	class Document;

	// Factory Method - Product
	class Text : public virtual Node
	{
	public:
		virtual ~Text()	{}

		virtual const std::string &	getName(void)							= 0;
		virtual const std::string &	getData(void)							= 0;
		virtual const std::string &	getValue(void)							= 0;
		virtual void			setData(const std::string & value)				= 0;
		virtual void			setValue(const std::string & value)				= 0;
		virtual int			getLength(void)							= 0;
		virtual const std::string &	substringData(int offset, int count)				= 0;
		virtual void			appendData(const std::string & arg)				= 0;
		virtual void			insertData(int offset, const std::string & arg)			= 0;
		virtual void			deleteData(int offset, int count)				= 0;
		virtual void			replaceData(int offset, int count, const std::string & arg)	= 0;
		virtual Text *			splitText(int offset)						= 0;
	};
};

// Factory Method - Concrete Product
// Strategy Pattern - Concrete Strategy
class Text_Impl : public virtual dom::Text, Node_Impl
{
protected:
	Text_Impl(const std::string value, dom::Document * document);
public:
	friend class Document_Impl;

	virtual ~Text_Impl();

	virtual const std::string &	getName(void);
	virtual const std::string &	getData(void);
	virtual const std::string &	getValue(void);
	virtual void			setData(const std::string & value);
	virtual void			setValue(const std::string & value);
	virtual int			getLength(void);
	virtual const std::string &	substringData(int offset, int count);
	virtual void			appendData(const std::string & arg);
	virtual void			insertData(int offset, const std::string & arg);
	virtual void			deleteData(int offset, int count);
	virtual void			replaceData(int offset, int count, const std::string & arg);
	virtual dom::Text *		splitText(int offset);

	// Algorithm Interface (Strategy pattern)
	virtual void serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel);
};

// Decorator Pattern - Concrete Decorator (Decoding Node)
// class TextValidator : public virtual dom::Text, public virtual Node_Impl
// {
// private:
// 	dom::Text* wrappedText;
// 	XMLValidator* validator;

// public:
// 	DocumentValidator(dom::Text* doc, XMLValidator* val);

// 	virtual ~TextValidator();

// 	virtual const std::string &	getName(void) { return wrappedText->getName(); }
// 	virtual const std::string &	getData(void) { return wrappedText->getData(); }
// 	virtual const std::string &	getValue(void) { return wrappedText->getValue(); }
// 	virtual void			setData(const std::string & value);
// 	virtual void			setValue(const std::string & value);
// 	virtual int			getLength(void) { return wrappedText->getLength(); }
// 	virtual const std::string &	substringData(int offset, int count) { return wrappedText->substringData(offset, count); }
// 	virtual void			appendData(const std::string & arg);
// 	virtual void			insertData(int offset, const std::string & arg);
// 	virtual void			deleteData(int offset, int count);
// 	virtual void			replaceData(int offset, int count, const std::string & arg);
// 	virtual dom::Text *		splitText(int offset) { return wrappedText->splitText(offset); }

// 	// Algorithm Interface (Strategy pattern)
// 	virtual void serialize(SerializationStrategy* strategy, std::fstream & file, int indentationLevel) { wrappedText->serialize(strategy, file, indentationLevel); }

// };

#endif // TEXT_H
