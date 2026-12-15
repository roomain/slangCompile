#pragma once
/***********************************************
* @headerfile ShaderGLSLCompiler.h
* @date 16 / 11 / 2026
* @author Roomain
************************************************/
#include "Compiler.h"
#include "ShaderDataDescription.h"

class ShaderGLSLCompiler : public Compiler<ShaderDescription>
{
private:
	static int getShaderInfo(const std::string& a_filename, ShaderDescription& a_desc);
	bool m_bIsInittialized = false;

protected:
	CompilerError internal_compile(const std::string& a_filename) override;

public:
	ShaderGLSLCompiler();
	~ShaderGLSLCompiler() override;
};



