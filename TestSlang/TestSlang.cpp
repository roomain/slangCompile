// TestSlang.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <filesystem>
#include <string>
#include <array>
#include <chrono>
#include "Resource.h"
#include "ShaderDataDescription.h"
#include "ShaderGLSLCompiler.h"
#include "ShaderSlangCompiler.h"
#include "ReflectionDisplay.h"

void serialize(std::ofstream& a_file, const ShaderDescription& a_desc)
{
	a_file.write(reinterpret_cast<const char*>(&a_desc), sizeof(ShaderDescription));
}

ShaderDescription deserialize(std::ifstream& a_file)
{
	ShaderDescription desc;
	a_file.read(reinterpret_cast<char*>(&desc), sizeof(ShaderDescription));
	return desc;
}

const std::vector<std::string> g_shaderExt = {
				".slang",
				".vert",
				".tesc",
				".tese",
				".geom",
				".frag",
				".comp",
				".task",
				".mesh",
};

class ResourcesLogging : public IResourcesLogging
{
public:
	ResourcesLogging() = default;
	~ResourcesLogging() = default;

	void logCompileError(const std::string& a_message) override
	{
		std::cerr << "Compile Error: " << a_message << "\n";
	}

	void range(const unsigned int a_range, const unsigned int a_current)override
	{
		float percent = static_cast<float>(a_current) / static_cast<float>(a_range) * 100;
		std::cout << "\r" << static_cast<int>(percent) << " %" << std::flush;
	}
};

int main()
{
	auto path = std::filesystem::current_path();
	std::cout << "Current path: " << path.string() << "\n";

	BinaryCodec<ShaderDescription> codec
	{
		serialize, deserialize
	};

	ResourcesLogging logger;

	// pb pour fichier shader dont la compilation génère plusieurs shaders !!!!
	// A corriger car soucis dans comparaison
	Resource shaderRes("ShaderResource.res", 1, codec);
	shaderRes.addCompiler<ShaderGLSLCompiler>(".vert");
	shaderRes.addCompiler<ShaderGLSLCompiler>(".tesc");
	shaderRes.addCompiler<ShaderGLSLCompiler>(".tese");
	shaderRes.addCompiler<ShaderGLSLCompiler>(".geom");
	shaderRes.addCompiler<ShaderGLSLCompiler>(".frag");
	shaderRes.addCompiler<ShaderGLSLCompiler>(".comp");
	shaderRes.addCompiler<ShaderGLSLCompiler>(".task");
	shaderRes.addCompiler<ShaderGLSLCompiler>(".mesh");
	shaderRes.addCompiler<ShaderSlangCompiler>(".slang");

	std::chrono::time_point<std::chrono::steady_clock> start = std::chrono::steady_clock::now();
	shaderRes.update(logger, path.string() + R"(\..\shader_diff)", g_shaderExt);
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
	std::cout << "\n\nUpdate duration: " << duration << "ms\n\n\n";

	if (shaderRes.isLoaded())
	{
		size_t index = 0;
		for (auto descIter = shaderRes.cbegin(); descIter != shaderRes.cend(); ++descIter)
		{
			reflectionDisplay(shaderRes.read(index), *descIter);
			++index;
			std::cout << "\n";
		}
	}
	return 0;
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
