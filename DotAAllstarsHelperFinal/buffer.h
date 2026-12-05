#pragma once


#include "Main.h"
#include "Storm.h"

#pragma pack(push,1)


//extern int memoryleakcheck;

void  __stdcall AddNewLineToJassLog(const char* s);
void __stdcall  AddNewLineToDotaChatLog(const char* s);
void __stdcall  AddNewLineToDotaHelperLog(const char* s, int line);//( const char * s, int line );
void __stdcall  AddNewLineToJassNativesLog(const char* s);
void __stdcall EnableErrorHandler(int);
void __stdcall DisableErrorHandler(int);


//extern int memoryleakcheck;

class StormBuffer
{
private:

public:
	unsigned char* buf = nullptr;
	unsigned long length = 0;
	bool NeedClear = false;
	~StormBuffer( )
	{
		try
		{
			Clear();
		}
		catch (...)
		{

		}
	}
	StormBuffer()
	{
		buf = 0;
		length = 0;
	}
	StormBuffer(unsigned long l)
	{
		Clear();
		buf = (unsigned char*)Storm::MemAlloc(l);
		NeedClear = true;
		length = l;
	}
	StormBuffer(unsigned char* b, unsigned long l)
	{
		Clear();
		buf = b;
		length = l;
	}

	void Resize(unsigned long l)
	{
		Clear();
		buf = (unsigned char*)Storm::MemAlloc(l);
		NeedClear = true;
		length = l;
	}

	unsigned char* GetData()
	{
		return buf;
	}
	unsigned char* GetData(int offset)
	{
		return &buf[offset];
	}

	unsigned long GetSize()
	{
		return length;
	}

	void Clear()
	{
		//	memoryleakcheck--;
		if (buf != NULL)
		{
			if (NeedClear)
				Storm::MemFree(buf);
		}
		length = 0;
		buf = NULL;
		NeedClear = false;
	}

	StormBuffer& copy_to_new(const StormBuffer& CopyObject)
	{
		Copy(CopyObject);
		return (*this);
	}

	void Allocate(size_t s)
	{
		Clear(); Resize(s);
	}

	void Copy(const StormBuffer& a)
	{
		if (this == &a)
			return;
		if (!a.length)
		{
			Clear();
			return;
		}
		if (!a.buf)
			return;
		// Copy before releasing this buffer: a may be a borrowed view into it.
		const unsigned long newLength = a.length;
		unsigned char* newBuffer = (unsigned char*)Storm::MemAlloc(newLength);
		if (!newBuffer)
			return;
		std::memcpy(newBuffer, a.buf, newLength);
		Clear();
		buf = newBuffer;
		length = newLength;
		NeedClear = true;
	}

	StormBuffer(const StormBuffer& CopyObject)
	{
		Clear();
		Copy(CopyObject);
	}

	StormBuffer& operator =(const StormBuffer& CopyObject)
	{
		// Legacy assignment borrows the source buffer; Copy() makes an owned copy.
		if (this == &CopyObject)
			return (*this);
		if (buf && buf == CopyObject.buf)
		{
			// Keep any existing ownership when both objects refer to the same block.
			length = CopyObject.length;
			return (*this);
		}
		Clear();
		length = CopyObject.length;
		buf = CopyObject.buf;
		return (*this);
	}
	StormBuffer& operator =(const std::string& CopyString)
	{
		Resize(static_cast<int>(CopyString.size()));
		std::memcpy(buf, CopyString.c_str(), length);
		return (*this);
	}

	unsigned char& operator [](int Index)
	{
		return buf[Index];
	}
};

typedef struct StormBufferList
{
	char** buf;
	unsigned long length;
	StormBufferList()
	{

		buf = 0;
		length = 0;
	}
	StormBufferList(unsigned long l)
	{
		buf = (char**)Storm::MemAlloc(l);
		length = l;
	}
	StormBufferList(char** b, unsigned long l)
	{

		buf = b;
		length = l;
	}
} StormBufferList;


#pragma pack(pop)