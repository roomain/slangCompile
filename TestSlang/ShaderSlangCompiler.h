#pragma once
/***********************************************
* @headerfile ShaderSlangCompiler.h
* @date 16 / 11 / 2026
* @author Roomain
************************************************/
#include <slang.h>
#include <slang-com-ptr.h>
#include "ShaderDataDescription.h"
#include "Compiler.h"

class ShaderSlangCompiler : public Compiler<ShaderDescription>
{
private:
	Slang::ComPtr<slang::IGlobalSession> m_globalSession;
	Slang::ComPtr<slang::ISession> m_session;

	struct EntryPoint
	{
		VkShaderStageFlagBits stage;
		std::string name;
		Slang::ComPtr<slang::IEntryPoint> entryPoint;
	};

	bool getEntryPoints(slang::IModule* a_module, std::vector<EntryPoint>& a_entryPoints)const;
	static VkShaderStageFlagBits convert(const SlangStage a_stage);

protected:
	CompilerError internal_compile(const std::string& a_filename) override;

public:
	ShaderSlangCompiler();
	~ShaderSlangCompiler()override;
};


