#pragma once
#include <map>
#include "ModelLoader.h"
#include "Material.h"
#include "Util.h"
#include "MaterialTriangle.h"
#include "MaterialModel.h"

// Este va a leer el obj pero previamente va a leer el archivo de materiales.
class MaterialModelLoader : public ModelLoader
{
private:
	MaterialModel materialModel; // Modelo
	string currentMaterial; // Material actual.
	map<string, Material> materials; // Mapa de materiales.
	string modelsFolder; // Carpeta donde encontramos los materiales.
	void loadMaterials(string fileName); // Carga de los materiales.
	MaterialTriangle parseObjMaterialTriangle(const string& line); // Parseo de un triángulo con material.
	MaterialTriangle center(MaterialTriangle triangle); // Centrado de un triángulo con material.

public:
	MaterialModelLoader(string modelsFolderArgument = " ", float scaleArgument = 1) : ModelLoader(scaleArgument), modelsFolder(modelsFolderArgument) {
	}
	void LoadModel(const string& filePath);
	inline string GetModelsFolder() const { return this->modelsFolder; }
	inline void SetModelsFolder(const string& modelsFolderToSet) {
		this->modelsFolder = modelsFolderToSet;
	}
	inline MaterialModel GetMaterialModel() { return this->materialModel; }
	void Clear();
};