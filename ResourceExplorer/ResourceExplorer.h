#pragma once
#include <memory>
#include <QtWidgets/QMainWindow>
#include "ui_ResourceExplorer.h"
#include "Resource.h"
#include "ShaderDataDescription.h"
#include "spirv_reflect.h"

class QTreeWidgetItem;

class ResourceExplorer : public QMainWindow
{
    Q_OBJECT

public:
    ResourceExplorer(QWidget *parent = nullptr);
    ~ResourceExplorer();

private slots:
    void onOpen();
    void onItemSelected();
    void onFilter(const QString&);

private:
    Ui::ResourceExplorerClass ui;
    std::unique_ptr<Resource<ShaderDescription>> m_resources;
    BinaryCodec<ShaderDescription> m_codec;


    struct ShaderReflection
    {
        SpvReflectShaderModule module;
        std::vector<SpvReflectDescriptorBinding*> binding;
        std::vector<SpvReflectInterfaceVariable*> input;
        std::vector<SpvReflectInterfaceVariable*> output;
        std::vector<SpvReflectBlockVariable*> pushConstant;
    };
    std::vector<ShaderReflection> m_shaderReflect;

    enum NodeType
    {
        None = 0,
        Binding = 1,
        Variable = 2,
        PushConstant = 3
    };

    void loadResource();
    void addShader(const ShaderDescription* a_desc, const ShaderReflection& a_shader);
    void setup(const SpvReflectDescriptorBinding* a_binding, QTreeWidgetItem* pParent);
    void setup(const SpvReflectInterfaceVariable* a_var, QTreeWidgetItem* pParent);
    void setup(const SpvReflectBlockVariable* a_pushConst, QTreeWidgetItem* pParent);

    [[nodiscard]] const ShaderReflection* getReflection(QTreeWidgetItem* pItem)const;
    void display(const SpvReflectDescriptorBinding* a_binding)const;
    void display(const SpvReflectInterfaceVariable* a_var)const;
    void display(const SpvReflectBlockVariable* a_pushConst)const;
};

