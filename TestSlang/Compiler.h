#pragma once
/***********************************************
* @headerfile Compiler.h
* @date 29 / 08 / 2026
* @author Roomain
************************************************/
#include <string>
#include <type_traits>
#include <format>
#include <vector>
#include <utility>
#include "BinaryData.h"

struct CompilerError
{
	enum class Type
	{
		NoError,
		InitError,
		WrongExtension,
		CompileError,
		LinkError,
		SpirvGen
	};

	Type errorType = Type::NoError;
	std::string info;

	std::string errorMessage()const
	{
		switch (errorType)
		{
		case Type::InitError:
			return std::format("Compiler init error: {}", info);
		case Type::WrongExtension:
			return std::format("Wrong file extension: {}", info);
		case Type::CompileError:
			return std::format("Compile error: {}", info);
		case Type::LinkError:
			return std::format("Link error: {}", info);
		case Type::SpirvGen:
			return std::format("Spirv Generation: {}", info);
		}
		return "";
	}
};

template <typename Desc> requires std::is_base_of_v<DataDescription, Desc>
using CompilationPair = std::pair<Desc, Binary>;

/*@brief interface for compiler*/
template<typename Description> requires std::is_base_of_v<DataDescription, Description>
class Compiler
{
private:
	std::vector<CompilationPair<Description>> m_compiledResults;

protected:

	[[nodiscard]] constexpr size_t compiledCount()const { return m_compiledResults.size(); }
	void append(const Description& a_desc, const Binary& a_compiled)
	{
		m_compiledResults.emplace_back(a_desc, a_compiled);
	}

	virtual CompilerError internal_compile(const std::string& a_filename) = 0;

public:
	Compiler() = default;
	virtual ~Compiler() = default;
	/*@brief compile shader to spirv*/
	CompilerError compile(const std::string& a_filename)
	{
		m_compiledResults.clear();
		return internal_compile(a_filename);
	}

	using iterator = std::vector<CompilationPair<Description>> ::iterator;
	[[nodiscard]] inline iterator begin() { return m_compiledResults.begin(); }
	[[nodiscard]] inline iterator end() { return m_compiledResults.end(); }
};

