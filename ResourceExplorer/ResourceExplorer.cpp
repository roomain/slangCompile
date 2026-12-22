#include "ResourceExplorer.h"
#include <qfiledialog.h>
#include <qicon.h>
#include "enumerate.h"
#include <iostream>


[[nodiscard]] const QString toQString(const SpvStorageClass a_storageClass)
{
    switch (a_storageClass)
    {
    case SpvStorageClassUniformConstant:
        return "SpvStorageClassUniformConstant";
    case SpvStorageClassInput:
        return "SpvStorageClassInput";
    case SpvStorageClassUniform:
        return "SpvStorageClassUniform";
    case SpvStorageClassOutput:
        return "SpvStorageClassOutput";
    case SpvStorageClassWorkgroup:
        return "SpvStorageClassWorkgroup";
    case SpvStorageClassCrossWorkgroup:
        return "SpvStorageClassCrossWorkgroup";
    case SpvStorageClassPrivate:
        return "SpvStorageClassPrivate";
    case SpvStorageClassFunction:
        return "SpvStorageClassFunction";
    case SpvStorageClassGeneric:
        return "SpvStorageClassGeneric";
    case SpvStorageClassPushConstant:
        return "SpvStorageClassPushConstant";
    case SpvStorageClassAtomicCounter:
        return "SpvStorageClassAtomicCounter";
    case SpvStorageClassImage:
        return "SpvStorageClassImage";
    case SpvStorageClassStorageBuffer:
        return "SpvStorageClassStorageBuffer";
    case SpvStorageClassTileImageEXT:
        return "SpvStorageClassTileImageEXT";
    case SpvStorageClassTileAttachmentQCOM:
        return "SpvStorageClassTileAttachmentQCOM";
    case SpvStorageClassNodePayloadAMDX:
        return "SpvStorageClassNodePayloadAMDX";
    case SpvStorageClassCallableDataKHR:
        return "SpvStorageClassCallableDataKHR";
    case SpvStorageClassIncomingCallableDataKHR:
        return "SpvStorageClassIncomingCallableDataKHR";
    case SpvStorageClassRayPayloadKHR:
        return "SpvStorageClassRayPayloadKHR";
    case SpvStorageClassHitAttributeKHR:
        return "SpvStorageClassHitAttributeKHR";
    case SpvStorageClassIncomingRayPayloadKHR:
        return "SpvStorageClassIncomingRayPayloadKHR";
    case SpvStorageClassShaderRecordBufferKHR:
        return "SpvStorageClassShaderRecordBufferKHR";
    case SpvStorageClassPhysicalStorageBuffer:
        return "SpvStorageClassPhysicalStorageBuffer";
    case SpvStorageClassHitObjectAttributeNV:
        return "SpvStorageClassHitObjectAttributeNV";
    case SpvStorageClassTaskPayloadWorkgroupEXT:
        return "SpvStorageClassTaskPayloadWorkgroupEXT";
    case SpvStorageClassHitObjectAttributeEXT:
        return "SpvStorageClassHitObjectAttributeEXT";
    case SpvStorageClassCodeSectionINTEL:
        return "SpvStorageClassCodeSectionINTEL";
    case SpvStorageClassDeviceOnlyALTERA:
        return "SpvStorageClassDeviceOnlyALTERA";
    case SpvStorageClassHostOnlyALTERA:
        return "SpvStorageClassHostOnlyALTERA";
    }
    return "";
}


QString toQString(const SpvReflectDescriptorType a_type)
{

    switch (a_type)
    {
    case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLER:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLER";
    case SPV_REFLECT_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER";
    case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLED_IMAGE";
    case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_IMAGE:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_IMAGE";
    case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER";
    case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER";
    case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER";
    case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER";
    case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC";
    case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC";
    case SPV_REFLECT_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_INPUT_ATTACHMENT";
    case SPV_REFLECT_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR";
    case SPV_REFLECT_DESCRIPTOR_TYPE_TENSOR_ARM:
        return "SPV_REFLECT_DESCRIPTOR_TYPE_TENSOR_ARM";
    }
    return "";
}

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
    QObject::connect(ui.twShaderData, &QTreeWidget::itemSelectionChanged, this, &ResourceExplorer::onItemSelected); 
    QObject::connect(ui.lEdtFilter, &QLineEdit::textChanged, this, &ResourceExplorer::onFilter);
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

void ResourceExplorer::onFilter(const QString& a_filter)
{
    const int topCount = ui.twShaderData->topLevelItemCount();
    for (int index = 0; index < topCount; ++index)
    {
        auto item = ui.twShaderData->topLevelItem(index);
        item->setHidden(!item->text(0).contains(a_filter, Qt::CaseInsensitive) && !a_filter.isEmpty());
    }
}

void ResourceExplorer::onItemSelected()
{
    ui.tbWData->clear();
    ui.tbWData->setRowCount(0);
    auto selectedItems = ui.twShaderData->selectedItems();
    if (!selectedItems.isEmpty())
    {
        auto var = selectedItems[0]->data(0, Qt::UserRole);
        if (var.isValid())
        {
            switch (static_cast<NodeType>(var.toInt()))
            {
            case ResourceExplorer::None:
            {
                const auto pReflect = getReflection(selectedItems[0]);
                //display(reinterpret_cast<const SpvReflectDescriptorBinding*>(selectedItems[0]->data(0, Qt::UserRole + 1).toULongLong()))
            }
                break;
            case ResourceExplorer::Binding:
            {
                const auto pReflect = getReflection(selectedItems[0]);
                display(reinterpret_cast<const SpvReflectDescriptorBinding*>(selectedItems[0]->data(0, Qt::UserRole + 1).toULongLong()));
            }
                break;
            case ResourceExplorer::Variable:
            {
                const auto pReflect = getReflection(selectedItems[0]);
                display(reinterpret_cast<const SpvReflectInterfaceVariable*>(selectedItems[0]->data(0, Qt::UserRole + 1).toULongLong()));
            }
                break;
            case ResourceExplorer::PushConstant:
            {
                const auto pReflect = getReflection(selectedItems[0]);
                display(reinterpret_cast<const SpvReflectBlockVariable*>(selectedItems[0]->data(0, Qt::UserRole + 1).toULongLong()));
            }
                break;
            default:
                break;
            }
        }
        else if(int index = ui.twShaderData->indexOfTopLevelItem(selectedItems[0]); index >= 0)
        {
            ui.tbWData->setColumnCount(1);
            ui.tbWData->setRowCount(1);
            auto bin = m_resources->read(index);
            QString source(bin.data());
            ui.tbWData->setItem(0, 0, new QTableWidgetItem(source));
        }
    }
}

const ResourceExplorer::ShaderReflection* ResourceExplorer::getReflection(QTreeWidgetItem* pItem)const
{
    QTreeWidgetItem* lastParent = pItem->parent();
    while(auto temp = lastParent->parent())
    {
        lastParent = temp;
    }
    int index = ui.twShaderData->indexOfTopLevelItem(lastParent);
    if (index >= 0)
        return &m_shaderReflect[index];
    return nullptr;
}

void ResourceExplorer::display(const SpvReflectDescriptorBinding* a_binding)const
{
    ui.tbWData->setColumnCount(2);
    ui.tbWData->setRowCount(4);

    ui.tbWData->setItem(0, 0, new QTableWidgetItem("Object Type"));
    ui.tbWData->setItem(0, 1, new QTableWidgetItem("SpvReflectDescriptorBinding"));

    ui.tbWData->setItem(1, 0, new QTableWidgetItem("Binding"));
    ui.tbWData->setItem(1, 1, new QTableWidgetItem(QString("%1").arg(a_binding->binding)));
    ui.tbWData->setItem(2, 0, new QTableWidgetItem("Set"));
    ui.tbWData->setItem(2, 1, new QTableWidgetItem(QString("%1").arg(a_binding->set)));
    ui.tbWData->setItem(3, 0, new QTableWidgetItem("Type"));
    ui.tbWData->setItem(3, 1, new QTableWidgetItem(toQString(a_binding->descriptor_type)));
}

void ResourceExplorer::display(const SpvReflectInterfaceVariable* a_var)const
{
    ui.tbWData->setColumnCount(2);
    ui.tbWData->setRowCount(1);
    int iCount = 0;
    ui.tbWData->setItem(iCount, 0, new QTableWidgetItem("Object Type"));
    ui.tbWData->setItem(iCount, 1, new QTableWidgetItem("SpvReflectInterfaceVariable"));
    ++iCount;
    ui.tbWData->setRowCount(iCount + 1);
    ui.tbWData->setItem(iCount, 0, new QTableWidgetItem("Location"));
    ui.tbWData->setItem(iCount, 1, new QTableWidgetItem(QString("%1").arg(a_var->location)));
    ++iCount;

    if (a_var->numeric.vector.component_count > 1)
    {
        ui.tbWData->setRowCount(iCount + 1);
        ui.tbWData->setItem(iCount, 0, new QTableWidgetItem("Vector"));
        ui.tbWData->setItem(iCount, 1, new QTableWidgetItem(QString("[%1]")
            .arg(a_var->numeric.vector.component_count)));
        ++iCount;
    }

    if (a_var->numeric.matrix.column_count > 0)
    {
        ui.tbWData->setRowCount(iCount + 1);
        ui.tbWData->setItem(iCount, 0, new QTableWidgetItem("Matrix"));
        ui.tbWData->setItem(iCount, 1, new QTableWidgetItem(QString("[%1,%2]")
            .arg(a_var->numeric.matrix.row_count)
            .arg(a_var->numeric.matrix.column_count)));
        ++iCount;
    }

    if (a_var->semantic)
    {
        ui.tbWData->setRowCount(iCount + 1);
        ui.tbWData->setItem(iCount, 0, new QTableWidgetItem("Semantic"));
        ui.tbWData->setItem(iCount, 1, new QTableWidgetItem(QString("%1").arg(a_var->semantic)));
        ++iCount;
    }


    ui.tbWData->setRowCount(iCount + 1);
    ui.tbWData->setItem(iCount, 0, new QTableWidgetItem("Storage class"));
    ui.tbWData->setItem(iCount, 1, new QTableWidgetItem(toQString(a_var->storage_class)));
}

void ResourceExplorer::display(const SpvReflectBlockVariable* a_pushConst)const
{
    ui.tbWData->setColumnCount(2);
    ui.tbWData->setRowCount(3);
    ui.tbWData->setItem(0, 0, new QTableWidgetItem("Object Type"));
    ui.tbWData->setItem(0, 1, new QTableWidgetItem("SpvReflectBlockVariable"));
    ui.tbWData->setItem(1, 0, new QTableWidgetItem("Size"));
    ui.tbWData->setItem(1, 1, new QTableWidgetItem(QString("%1").arg(a_pushConst->size)));
    ui.tbWData->setItem(2, 0, new QTableWidgetItem("Padded Size"));
    ui.tbWData->setItem(2, 1, new QTableWidgetItem(QString("%1").arg(a_pushConst->padded_size)));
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

            addShader(&*descIter, shaderReflect);
            m_shaderReflect.emplace_back(std::move(shaderReflect));

            ++index;
        }
    }
}


void ResourceExplorer::setup(const SpvReflectDescriptorBinding* a_binding, QTreeWidgetItem* pParent)
{
    if (!QString(a_binding->name).isEmpty())
    {
        QTreeWidgetItem* pNode = new QTreeWidgetItem(pParent);
        pNode->setText(0, QString(a_binding->name));
        pNode->setIcon(0, QIcon(":/ResourceExplorer/binding.png"));
        pNode->setData(0, Qt::UserRole, ResourceExplorer::Binding);
        pNode->setData(0, Qt::UserRole + 1, reinterpret_cast<uint64_t>(a_binding));
        if (a_binding->block.member_count > 0)
        {
            for (uint32_t i = 0; i < a_binding->block.member_count; ++i)
                setup(&a_binding->block.members[i], pNode);
        }
    }
}

void ResourceExplorer::setup(const SpvReflectInterfaceVariable* a_var, QTreeWidgetItem* pParent)
{
    if (!QString(a_var->name).isEmpty() && a_var->built_in < 0)
    {
        QTreeWidgetItem* pNode = new QTreeWidgetItem(pParent);
        pNode->setText(0, QString(a_var->name));
        pNode->setIcon(0, QIcon(":/ResourceExplorer/variable.png"));
        pNode->setData(0, Qt::UserRole, ResourceExplorer::Variable);
        pNode->setData(0, Qt::UserRole + 1, reinterpret_cast<uint64_t>(a_var));
        if (a_var->member_count > 0)
        {
            for (uint32_t i = 0; i < a_var->member_count; ++i)
                setup(&a_var->members[i], pNode);
        }
    }
}

void ResourceExplorer::setup(const SpvReflectBlockVariable* a_pushConst, QTreeWidgetItem* pParent)
{
    if (!QString(a_pushConst->name).isEmpty())
    {
        QTreeWidgetItem* pNode = new QTreeWidgetItem(pParent);
        pNode->setText(0, QString(a_pushConst->name));
        pNode->setIcon(0, QIcon(":/ResourceExplorer/pushConstant.png"));
        pNode->setData(0, Qt::UserRole, ResourceExplorer::PushConstant);
        pNode->setData(0, Qt::UserRole + 1, reinterpret_cast<uint64_t>(a_pushConst));
        if (a_pushConst->member_count > 0)
        {
            for (uint32_t i = 0; i < a_pushConst->member_count; ++i)
                setup(&a_pushConst->members[i], pNode);
        }
    }
}

void ResourceExplorer::addShader(const ShaderDescription* a_desc, const ShaderReflection& a_shader)
{
    QTreeWidgetItem* ptreeNode = new QTreeWidgetItem();
    ptreeNode->setText(0, QString(a_desc->dataName.data()));
    switch (a_desc->shaderStage)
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
        setup(bind, ptreeNode);

    for (const auto var : a_shader.input)
        setup(var, ptreeNode);

    for (const auto var : a_shader.output)
        setup(var, ptreeNode);

    for (const auto constant : a_shader.pushConstant)
        setup(constant, ptreeNode);

    ui.twShaderData->addTopLevelItem(ptreeNode);
}