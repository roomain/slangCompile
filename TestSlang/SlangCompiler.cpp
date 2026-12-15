//#include "SlangCompiler.h"
//#include <iostream>
//
//SlangCompiler::SlangCompiler()
//{
//	// global session
//	if (SLANG_FAILED(slang::createGlobalSession(m_ctx.globalSession.writeRef())))
//	{
//		std::cerr << "Can't create slang global session.\n";
//		return;
//	}
//
//	SlangSpirVSession session;
//	session.target.format = SLANG_SPIRV;
//	session.target.profile = m_ctx.globalSession->findProfile("spirv_1_5");
//	session.sessionDesc.targetCount = 1;
//	session.sessionDesc.targets = &session.target;
//	m_ctx.globalSession->createSession(session.sessionDesc, m_ctx.session.writeRef());
//}
//
//Binary SlangCompiler::compile(const std::string& a_filename)
//{
//	Slang::ComPtr<slang::IBlob> diagnostics;
//	//---------------------------------------
//	// Load module
//	//---------------------------------------
//
//	auto slangModule = m_ctx.session->loadModule(a_filename.c_str(), diagnostics.writeRef());
//
//	if (!slangModule)
//	{
//		if (diagnostics)
//			std::cerr << static_cast<const char*>(diagnostics->getBufferPointer()) << "\n";
//
//		return Binary{};
//	}
//
//	//---------------------------------------
//	// Entry point
//	//---------------------------------------
//
//	const SlangInt32 entryPointCount = slangModule->getDefinedEntryPointCount();
//	std::vector<Slang::ComPtr<slang::IEntryPoint>> entryPointsList(entryPointCount);
//	for (SlangInt32 index = 0; index < entryPointCount; ++index)
//	{
//		if (SLANG_FAILED(slangModule->getDefinedEntryPoint(index, entryPointsList[index].writeRef())))
//			std::cerr << "can't get entry point.\n";
//	}
//
//	std::cout << "Entry point count: " << entryPointCount << "\n";
//
//	if (entryPointsList.empty())
//	{
//		std::cerr << "No entry points\n";
//		return Binary{};
//	}
//
//	//---------------------------------------
//	// Compose
//	//---------------------------------------
//	std::array<slang::IComponentType* const, 2> components = { slangModule, entryPointsList[0] };
//	Slang::ComPtr<slang::IComponentType> program;
//
//	if (SLANG_FAILED(m_ctx.session->createCompositeComponentType(components.data(), 2, program.writeRef(), diagnostics.writeRef())))
//	{
//		if (diagnostics)
//			std::cerr << static_cast<const char*>(diagnostics->getBufferPointer()) << "\n";
//
//		return Binary{};
//	}
//
//	//---------------------------------------
//	// Link
//	//---------------------------------------
//	Slang::ComPtr<slang::IComponentType> linkedProgram;
//	if (SLANG_FAILED(program->link(linkedProgram.writeRef(), diagnostics.writeRef())))
//	{
//		if (diagnostics)
//			std::cerr << static_cast<const char*>(diagnostics->getBufferPointer()) << "\n";
//
//		return Binary{};
//	}
//
//	//---------------------------------------
//	// Generate SPIR-V
//	//---------------------------------------
//	Slang::ComPtr<slang::IBlob> spirv;
//	if (SLANG_FAILED(linkedProgram->getEntryPointCode(0, 0, spirv.writeRef(), diagnostics.writeRef())))
//	{
//		if (diagnostics)
//			std::cerr << static_cast<const char*>(diagnostics->getBufferPointer()) << "\n";
//
//		return Binary{};
//	}
//
//	std::cout << a_filename << " successfully compiled\n";
//	const size_t wordCount = spirv->getBufferSize();
//
//	Binary bin(spirv->getBufferSize());
//	memcpy(bin.data(), spirv->getBufferPointer(), spirv->getBufferSize());
//	return bin;
//}