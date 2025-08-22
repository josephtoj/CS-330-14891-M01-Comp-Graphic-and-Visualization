///////////////////////////////////////////////////////////////////////////////
// shadermanager.cpp
// ============
// manage the loading and rendering of 3D scenes
//
//  AUTHOR: Brian Battersby - SNHU Instructor / Computer Science
//  Created for CS-330-Computational Graphics and Visualization, Nov. 1st, 2023
///////////////////////////////////////////////////////////////////////////////

#include "SceneManager.h"

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#endif

#include <glm/gtx/transform.hpp>
#include <iostream>

// declare the global variables
namespace
{
    const char* g_ModelName = "model";
    const char* g_ColorValueName = "objectColor";
    const char* g_TextureValueName = "objectTexture";
    const char* g_UseTextureName = "bUseTexture";
    const char* g_UseLightingName = "bUseLighting";

    // === ADDED: material + two lights (TOTAL_LIGHTS=4 in your fragment shader) ===
    // Material
    const char* g_Mat_AmbColor = "material.ambientColor";
    const char* g_Mat_AmbStr = "material.ambientStrength";
    const char* g_Mat_DiffColor = "material.diffuseColor";
    const char* g_Mat_SpecColor = "material.specularColor";
    const char* g_Mat_Shininess = "material.shininess";

    // Light 0 (key)
    const char* g_L0_Pos = "lightSources[0].position";
    const char* g_L0_Amb = "lightSources[0].ambientColor";
    const char* g_L0_Diff = "lightSources[0].diffuseColor";
    const char* g_L0_Spec = "lightSources[0].specularColor";
    const char* g_L0_Focal = "lightSources[0].focalStrength";
    const char* g_L0_SpecInt = "lightSources[0].specularIntensity";

    // Light 1 (fill)
    const char* g_L1_Pos = "lightSources[1].position";
    const char* g_L1_Amb = "lightSources[1].ambientColor";
    const char* g_L1_Diff = "lightSources[1].diffuseColor";
    const char* g_L1_Spec = "lightSources[1].specularColor";
    const char* g_L1_Focal = "lightSources[1].focalStrength";
    const char* g_L1_SpecInt = "lightSources[1].specularIntensity";

    // Lights 2 & 3 (disabled)
    const char* g_L2_Pos = "lightSources[2].position";
    const char* g_L2_Amb = "lightSources[2].ambientColor";
    const char* g_L2_Diff = "lightSources[2].diffuseColor";
    const char* g_L2_Spec = "lightSources[2].specularColor";
    const char* g_L2_Focal = "lightSources[2].focalStrength";
    const char* g_L2_SpecInt = "lightSources[2].specularIntensity";

    const char* g_L3_Pos = "lightSources[3].position";
    const char* g_L3_Amb = "lightSources[3].ambientColor";
    const char* g_L3_Diff = "lightSources[3].diffuseColor";
    const char* g_L3_Spec = "lightSources[3].specularColor";
    const char* g_L3_Focal = "lightSources[3].focalStrength";
    const char* g_L3_SpecInt = "lightSources[3].specularIntensity";
    // ======================================================================
}

/***********************************************************
 *  SceneManager()
 ***********************************************************/
SceneManager::SceneManager(ShaderManager* pShaderManager)
{
    m_pShaderManager = pShaderManager;
    m_basicMeshes = new ShapeMeshes();

    // initialize the texture collection
    for (int i = 0; i < 16; i++)
    {
        m_textureIDs[i].tag = "/0";
        m_textureIDs[i].ID = -1;
    }
    m_loadedTextures = 0;
}

/***********************************************************
 *  ~SceneManager()
 ***********************************************************/
SceneManager::~SceneManager()
{
    // clear the allocated memory
    m_pShaderManager = NULL;
    delete m_basicMeshes;
    m_basicMeshes = NULL;
    // destroy the created OpenGL textures
    DestroyGLTextures();
}

/***********************************************************
 *  CreateGLTexture()
 ***********************************************************/
bool SceneManager::CreateGLTexture(const char* filename, std::string tag)
{
    int width = 0;
    int height = 0;
    int colorChannels = 0;
    GLuint textureID = 0;

    // indicate to always flip images vertically when loaded
    stbi_set_flip_vertically_on_load(true);

    // try to parse the image data from the specified image file
    unsigned char* image = stbi_load(
        filename,
        &width,
        &height,
        &colorChannels,
        0);

    // if the image was successfully read from the image file
    if (image)
    {
        std::cout << "Successfully loaded image:" << filename << ", width:" << width << ", height:" << height << ", channels:" << colorChannels << std::endl;

        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        // set the texture wrapping parameters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        // set texture filtering parameters (allow mipmaps)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // if the loaded image is in RGB format
        if (colorChannels == 3)
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
        // if the loaded image is in RGBA format - it supports transparency
        else if (colorChannels == 4)
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
        else
        {
            std::cout << "Not implemented to handle image with " << colorChannels << " channels" << std::endl;
            stbi_image_free(image);
            return false;
        }

        // generate the texture mipmaps
        glGenerateMipmap(GL_TEXTURE_2D);

        // free the image data from local memory
        stbi_image_free(image);
        glBindTexture(GL_TEXTURE_2D, 0); // Unbind the texture

        // register the loaded texture if there's room
        if (m_loadedTextures < 16)
        {
            m_textureIDs[m_loadedTextures].ID = textureID;
            m_textureIDs[m_loadedTextures].tag = tag;
            m_loadedTextures++;
        }
        else
        {
            std::cout << "Texture limit reached; cannot store texture with tag: " << tag << std::endl;
        }

        return true;
    }

    std::cout << "Could not load image: " << filename << std::endl;
    return false;
}

/***********************************************************
 *  BindGLTextures()
 ***********************************************************/
void SceneManager::BindGLTextures()
{
    for (int i = 0; i < m_loadedTextures; i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, m_textureIDs[i].ID);
    }
}

/***********************************************************
 *  DestroyGLTextures()
 ***********************************************************/
void SceneManager::DestroyGLTextures()
{
    for (int i = 0; i < m_loadedTextures; i++)
    {
        // ideally should delete the texture; left commented to avoid changing original design assumptions
        // glDeleteTextures(1, &m_textureIDs[i].ID);
    }
}

/***********************************************************
 *  FindTextureID()
 ***********************************************************/
int SceneManager::FindTextureID(std::string tag)
{
    int textureID = -1;
    int index = 0;
    bool bFound = false;

    while ((index < m_loadedTextures) && (bFound == false))
    {
        if (m_textureIDs[index].tag.compare(tag) == 0)
        {
            textureID = m_textureIDs[index].ID;
            bFound = true;
        }
        else
            index++;
    }

    return textureID;
}

/***********************************************************
 *  FindTextureSlot()
 ***********************************************************/
int SceneManager::FindTextureSlot(std::string tag)
{
    int textureSlot = -1;
    int index = 0;
    bool bFound = false;

    while ((index < m_loadedTextures) && (bFound == false))
    {
        if (m_textureIDs[index].tag.compare(tag) == 0)
        {
            textureSlot = index;
            bFound = true;
        }
        else
            index++;
    }

    return textureSlot;
}

/***********************************************************
 *  SetTransformations()
 ***********************************************************/
void SceneManager::SetTransformations(
    glm::vec3 scaleXYZ,
    float XrotationDegrees,
    float YrotationDegrees,
    float ZrotationDegrees,
    glm::vec3 positionXYZ)
{
    glm::mat4 modelView;
    glm::mat4 scale = glm::scale(scaleXYZ);
    glm::mat4 rotationX = glm::rotate(glm::radians(XrotationDegrees), glm::vec3(1.0f, 0.0f, 0.0f));
    glm::mat4 rotationY = glm::rotate(glm::radians(YrotationDegrees), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 rotationZ = glm::rotate(glm::radians(ZrotationDegrees), glm::vec3(0.0f, 0.0f, 1.0f));
    glm::mat4 translation = glm::translate(positionXYZ);

    modelView = translation * rotationX * rotationY * rotationZ * scale;

    if (NULL != m_pShaderManager)
    {
        m_pShaderManager->setMat4Value(g_ModelName, modelView);
    }
}

/***********************************************************
 *  SetShaderColor()
 ***********************************************************/
void SceneManager::SetShaderColor(
    float redColorValue,
    float greenColorValue,
    float blueColorValue,
    float alphaValue)
{
    glm::vec4 currentColor(redColorValue, greenColorValue, blueColorValue, alphaValue);

    if (NULL != m_pShaderManager)
    {
        m_pShaderManager->setIntValue(g_UseTextureName, false);
        m_pShaderManager->setVec4Value(g_ColorValueName, currentColor);
    }
}

/***********************************************************
 *  SetShaderTexture()
 ***********************************************************/
void SceneManager::SetShaderTexture(
    std::string textureTag)
{
    if (NULL != m_pShaderManager)
    {
        int slot = FindTextureSlot(textureTag);
        if (slot >= 0)
        {
            m_pShaderManager->setIntValue(g_UseTextureName, true);
            m_pShaderManager->setSampler2DValue(g_TextureValueName, slot);
        }
        else
        {
            // fallback: disable texture if not found
            m_pShaderManager->setIntValue(g_UseTextureName, false);
            std::cout << "Warning: texture tag not found: " << textureTag << std::endl;
        }
    }
}

/***********************************************************
 *  SetTextureUVScale()
 ***********************************************************/
void SceneManager::SetTextureUVScale(float u, float v)
{
    if (NULL != m_pShaderManager)
    {
        m_pShaderManager->setVec2Value("UVscale", glm::vec2(u, v));
    }
}

/***********************************************************
 *  PrepareScene()
 ***********************************************************/
void SceneManager::PrepareScene()
{
    // load the two textures available in the project
    CreateGLTexture("../../Utilities/textures/rusticwood.jpg", "rusticwood"); // ground
    CreateGLTexture("../../Utilities/textures/stainless.jpg", "stainless");  // monitor screen

    // bind the textures so they are active on their units
    BindGLTextures();

    // load the required meshes
    m_basicMeshes->LoadPlaneMesh();
    m_basicMeshes->LoadBoxMesh();
    m_basicMeshes->LoadCylinderMesh();
}

/***********************************************************
 *  RenderScene()
 ***********************************************************/
void SceneManager::RenderScene()
{
    glm::vec3 scaleXYZ;
    float XrotationDegrees = 0.0f;
    float YrotationDegrees = 0.0f;
    float ZrotationDegrees = 0.0f;
    glm::vec3 positionXYZ;

    // === toned lighting: natural, not washed out (set once per frame) ===
    if (m_pShaderManager)
    {
        // Material: low ambient, modest diffuse, very soft spec
        m_pShaderManager->setVec3Value(g_Mat_AmbColor, glm::vec3(1.0f));   // white response
        m_pShaderManager->setFloatValue(g_Mat_AmbStr, 0.05f);               // low ambient
        m_pShaderManager->setVec3Value(g_Mat_DiffColor, glm::vec3(0.85f));  // reduced diffuse
        m_pShaderManager->setVec3Value(g_Mat_SpecColor, glm::vec3(0.6f));   // softer spec
        m_pShaderManager->setFloatValue(g_Mat_Shininess, 0.25f);            // spec multiplier

        // KEY light (neutral)
        m_pShaderManager->setVec3Value(g_L0_Pos, glm::vec3(-50.0f, 60.0f, -30.0f));
        m_pShaderManager->setVec3Value(g_L0_Amb, glm::vec3(0.010f));
        m_pShaderManager->setVec3Value(g_L0_Diff, glm::vec3(0.55f));
        m_pShaderManager->setVec3Value(g_L0_Spec, glm::vec3(0.90f));
        m_pShaderManager->setFloatValue(g_L0_Focal, 32.0f);
        m_pShaderManager->setFloatValue(g_L0_SpecInt, 0.12f);

        // FILL light (slightly warm)
        m_pShaderManager->setVec3Value(g_L1_Pos, glm::vec3(3.0f, 4.0f, 2.0f));
        m_pShaderManager->setVec3Value(g_L1_Amb, glm::vec3(0.0f));
        m_pShaderManager->setVec3Value(g_L1_Diff, glm::vec3(0.22f, 0.20f, 0.17f));
        m_pShaderManager->setVec3Value(g_L1_Spec, glm::vec3(0.50f, 0.45f, 0.40f));
        m_pShaderManager->setFloatValue(g_L1_Focal, 16.0f);
        m_pShaderManager->setFloatValue(g_L1_SpecInt, 0.06f);

        // Disable lights 2 & 3
        m_pShaderManager->setVec3Value(g_L2_Pos, glm::vec3(0.0f));
        m_pShaderManager->setVec3Value(g_L2_Amb, glm::vec3(0.0f));
        m_pShaderManager->setVec3Value(g_L2_Diff, glm::vec3(0.0f));
        m_pShaderManager->setVec3Value(g_L2_Spec, glm::vec3(0.0f));
        m_pShaderManager->setFloatValue(g_L2_Focal, 1.0f);
        m_pShaderManager->setFloatValue(g_L2_SpecInt, 0.0f);

        m_pShaderManager->setVec3Value(g_L3_Pos, glm::vec3(0.0f));
        m_pShaderManager->setVec3Value(g_L3_Amb, glm::vec3(0.0f));
        m_pShaderManager->setVec3Value(g_L3_Diff, glm::vec3(0.0f));
        m_pShaderManager->setVec3Value(g_L3_Spec, glm::vec3(0.0f));
        m_pShaderManager->setFloatValue(g_L3_Focal, 1.0f);
        m_pShaderManager->setFloatValue(g_L3_SpecInt, 0.0f);
    }
    // ===================================================================

    // Ground Plane with rustic wood texture tiled (LIGHTING ON)
    scaleXYZ = glm::vec3(20.0f, 1.0f, 10.0f);
    positionXYZ = glm::vec3(0.0f, 0.0f, 0.0f);
    SetTransformations(scaleXYZ, 0.0f, 0.0f, 0.0f, positionXYZ);
    SetShaderColor(1.0f, 1.0f, 1.0f, 1.0f); // neutral base
    SetTextureUVScale(4.0f, 4.0f); // tile the texture
    SetShaderTexture("rusticwood");
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 1); }
    m_basicMeshes->DrawPlaneMesh();

    // Monitor Screen (Box) with stainless texture (LIGHTING OFF)
    scaleXYZ = glm::vec3(3.0f, 2.0f, 0.2f);
    positionXYZ = glm::vec3(0.0f, 2.5f, 0.0f);
    SetTransformations(scaleXYZ, 0.0f, 0.0f, 0.0f, positionXYZ);
    SetShaderColor(1.0f, 1.0f, 1.0f, 1.0f);
    SetTextureUVScale(1.0f, 1.0f);
    SetShaderTexture("stainless");
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawBoxMesh();

    // Monitor Stand (Cylinder) – solid color (LIGHTING OFF)
    scaleXYZ = glm::vec3(0.2f, 1.0f, 0.2f);
    positionXYZ = glm::vec3(0.0f, 1.5f, 0.0f);
    SetTransformations(scaleXYZ, 90.0f, 0.0f, 0.0f, positionXYZ);
    SetShaderColor(0.3f, 0.3f, 0.3f, 1.0f);
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawCylinderMesh();

    // Monitor Base (Box) – solid color (LIGHTING OFF)
    scaleXYZ = glm::vec3(1.2f, 0.1f, 0.6f);
    positionXYZ = glm::vec3(0.0f, 1.0f, 0.0f);
    SetTransformations(scaleXYZ, 0.0f, 0.0f, 0.0f, positionXYZ);
    SetShaderColor(0.2f, 0.2f, 0.2f, 1.0f);
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawBoxMesh();

    // === NEW: Left side panel next to monitor (TEXTURED like monitor, LIGHTING OFF)
    scaleXYZ = glm::vec3(0.25f, 1.8f, 0.2f);
    positionXYZ = glm::vec3(-1.95f, 2.5f, 0.0f);
    SetTransformations(scaleXYZ, 0.0f, 0.0f, 0.0f, positionXYZ);
    SetShaderColor(1.0f, 1.0f, 1.0f, 1.0f);
    SetTextureUVScale(1.0f, 1.0f);
    SetShaderTexture("stainless");
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawBoxMesh();

    // === NEW: Right side panel next to monitor (TEXTURED like monitor, LIGHTING OFF)
    positionXYZ = glm::vec3(1.95f, 2.5f, 0.0f);
    SetTransformations(scaleXYZ, 0.0f, 0.0f, 0.0f, positionXYZ);
    SetShaderColor(1.0f, 1.0f, 1.0f, 1.0f);
    SetTextureUVScale(1.0f, 1.0f);
    SetShaderTexture("stainless");
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawBoxMesh();

    // === NEW: Keyboard (two simple boxes, LIGHTING OFF)
    // Base
    scaleXYZ = glm::vec3(2.8f, 0.08f, 1.0f);
    positionXYZ = glm::vec3(0.0f, 0.22f, 1.60f); // in front of the monitor (toward +Z)
    SetTransformations(scaleXYZ, -12.0f, 0.0f, 0.0f, positionXYZ); // subtle tilt
    SetShaderColor(0.10f, 0.10f, 0.10f, 1.0f);
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawBoxMesh();

    // Key field (thin layer on top)
    scaleXYZ = glm::vec3(2.6f, 0.02f, 0.90f);
    positionXYZ = glm::vec3(0.0f, 0.28f, 1.55f);
    SetTransformations(scaleXYZ, -12.0f, 0.0f, 0.0f, positionXYZ);
    SetShaderColor(0.18f, 0.18f, 0.18f, 1.0f);
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawBoxMesh();

    // === NEW: Mouse (right of keyboard, LIGHTING OFF)
    // Body
    scaleXYZ = glm::vec3(0.50f, 0.06f, 0.35f);
    positionXYZ = glm::vec3(1.70f, 0.24f, 1.55f); // to the right of the keyboard
    SetTransformations(scaleXYZ, -12.0f, 0.0f, 0.0f, positionXYZ); // same slight tilt as keyboard
    SetShaderColor(0.15f, 0.15f, 0.15f, 1.0f);
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawBoxMesh();

    // Scroll wheel (tiny cylinder on top/front center)
    scaleXYZ = glm::vec3(0.05f, 0.05f, 0.05f);
    positionXYZ = glm::vec3(1.70f, 0.29f, 1.48f);
    SetTransformations(scaleXYZ, -12.0f, 0.0f, 90.0f, positionXYZ);
    SetShaderColor(0.05f, 0.05f, 0.05f, 1.0f);
    if (NULL != m_pShaderManager) { m_pShaderManager->setIntValue(g_UseLightingName, 0); }
    m_basicMeshes->DrawCylinderMesh();
}

