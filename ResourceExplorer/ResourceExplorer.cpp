#include "ResourceExplorer.h"
#include <qfiledialog.h>
#include <qicon.h>
#include "enumerate.h"
#include <iostream>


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

ResourceExplorer::ResourceExplorer(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    QObject::connect(ui.actionOpen, &QAction::triggered, this, &ResourceExplorer::onOpen);
    QObject::connect(ui.actionClose, &QAction::triggered, this, &ResourceExplorer::close);
    m_codec.decode = deserialize;
    m_codec.encode = serialize;
}

ResourceExplorer::~ResourceExplorer()
{
}

void ResourceExplorer::onOpen()
{
    if (QString file = QFileDialog::getOpenFileName(this, "Load resource file", "", "Resource file(*.res)"); !file.isEmpty())
    {
        m_resources = std::make_unique<Resource<ShaderDescription>>(file.toStdString(), 1, m_codec);
        loadResource();
    }
}

void ResourceExplorer::loadResource()
{
    if (m_resources && m_resources->isLoaded())
    {
        ui.tbWData->clear();
        ui.twShaderData->clear();

        size_t index = 0;
        for (auto descIter = m_resources->cbegin(); descIter != m_resources->cend(); ++descIter)
        {
            ShaderReflection shaderReflect;
            auto dataByte = m_resources->read(index);
            spvReflectCreateShaderModule(dataByte.size(), dataByte.data(), &shaderReflect.module);
            if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(spvReflectEnumerateDescriptorBindings, shaderReflect.binding, SPV_REFLECT_RESULT_SUCCESS, &shaderReflect.module))
                std::cerr << "Can't reflect get binding" << "\n";
            if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(spvReflectEnumerateInputVariables, shaderReflect.input, SPV_REFLECT_RESULT_SUCCESS, &shaderReflect.module))
                std::cerr << "Can't reflect get input" << "\n";
            if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(spvReflectEnumerateOutputVariables, shaderReflect.output, SPV_REFLECT_RESULT_SUCCESS, &shaderReflect.module))
                std::cerr << "Can't reflect get output" << "\n";
            if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(spvReflectEnumeratePushConstantBlocks, shaderReflect.pushConstant, SPV_REFLECT_RESULT_SUCCESS, &shaderReflect.module))
                std::cerr << "Can't reflect get push constatn" << "\n";

            addShader(*descIter, shaderReflect);
            m_shaderReflect.emplace_back(std::move(shaderReflect));

            ++index;
        }
    }
}


void ResourceExplorer::setup(const SpvReflectDescriptorBinding& a_binding, QTreeWidgetItem* pParent)
{
    if (!QString(a_binding.name).isEmpty())
    {
        QTreeWidgetItem* pNode = new QTreeWidgetItem(pParent);
        pNode->setText(0, QString(a_binding.name));
        pNode->setIcon(0, QIcon(":/ResourceExplorer/binding.png"));
        pNode->setData(0, Qt::UserRole, ResourceExplorer::Binding);
        if (a_binding.block.member_count > 0)
        {
            for (uint32_t i = 0; i < a_binding.block.member_count; ++i)
                setup(a_binding.block.members[i], pNode);
        }
    }
}

void ResourceExplorer::setup(const SpvReflectInterfaceVariable& a_var, QTreeWidgetItem* pParent)
{
    if (!QString(a_var.name).isEmpty() && a_var.built_in < 0)
    {
        QTreeWidgetItem* pNode = new QTreeWidgetItem(pParent);
        pNode->setText(0, QString(a_var.name));
        pNode->setIcon(0, QIcon(":/ResourceExplorer/variable.png"));
        pNode->setData(0, Qt::UserRole, ResourceExplorer::Variable);
        if (a_var.member_count > 0)
        {
            for (uint32_t i = 0; i < a_var.member_count; ++i)
                setup(a_var.members[i], pNode);
        }
    }
}

void ResourceExplorer::setup(const SpvReflectBlockVariable& a_pushConst, QTreeWidgetItem* pParent)
{
    if (!QString(a_pushConst.name).isEmpty())
    {
        QTreeWidgetItem* pNode = new QTreeWidgetItem(pParent);
        pNode->setText(0, QString(a_pushConst.name));
        pNode->setIcon(0, QIcon(":/ResourceExplorer/pushConstant.png"));
        pNode->setData(0, Qt::UserRole, ResourceExplorer::PushConstant);
        if (a_pushConst.member_count > 0)
        {
            for (uint32_t i = 0; i < a_pushConst.member_count; ++i)
                setup(a_pushConst.members[i], pNode);
        }
    }
}

void ResourceExplorer::addShader(const ShaderDescription& a_desc, const ShaderReflection& a_shader)
{
    QTreeWidgetItem* ptreeNode = new QTreeWidgetItem();
    ptreeNode->setText(0, QString(a_desc.dataName.data()));
    switch (a_desc.shaderStage)
    {
       case VK_SHADER_STAGE_VERTEX_BIT:
           ptreeNode->setIcon(0, QIcon(":/ResourceExplorer/vertexShader.png"));
           break;
       case VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT:
       case VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT:
           ptreeNode->setIcon(0, QIcon(":/ResourceExplorer/tesselationShader.png"));
           break;
       case VK_SHADER_STAGE_GEOMETRY_BIT:
           ptreeNode->setIcon(0, QIcon(":/ResourceExplorer/vertexShader.png"));
           break;
       case VK_SHADER_STAGE_FRAGMENT_BIT:
           ptreeNode->setIcon(0, QIcon(":/ResourceExplorer/fragmentShader.png"));
           break;
       case VK_SHADER_STAGE_COMPUTE_BIT:
           ptreeNode->setIcon(0, QIcon(":/ResourceExplorer/computeShader.png"));
           break;
       case VK_SHADER_STAGE_RAYGEN_BIT_KHR:
           ptreeNode->setIcon(0, QIcon(":/ResourceExplorer/rayTracingShader.png"));
           break;
       case VK_SHADER_STAGE_MESH_BIT_EXT:
           ptreeNode->setIcon(0, QIcon(":/ResourceExplorer/meshShader.png"));
           break;
    }

    for (const auto bind : a_shader.binding)
        setup(*bind, ptreeNode);

    for (const auto var : a_shader.input)
        setup(*var, ptreeNode);

    for (const auto var : a_shader.output)
        setup(*var, ptreeNode);

    for (const auto constant : a_shader.pushConstant)
        setup(*constant, ptreeNode);

    ui.twShaderData->addTopLevelItem(ptreeNode);
}