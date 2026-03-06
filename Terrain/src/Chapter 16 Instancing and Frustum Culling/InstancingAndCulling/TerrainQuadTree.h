#pragma once

#include "../../Common/d3dUtil.h"
#include "../../Common/MathHelper.h"
#include <vector>
#include <memory>
#include <string>

struct TerrainTile
{
    int Level;
    int NodeX, NodeZ;
    float WorldMinX, WorldMinZ;
    float WorldSize;
    int HeightMapIndex;
    int DiffuseMapIndex;
    int NormalMapIndex;
    DirectX::XMFLOAT4X4 World;
    DirectX::XMFLOAT2 UVOffset;
    DirectX::XMFLOAT2 UVScale;
};

struct TerrainTileInstance
{
    DirectX::XMFLOAT4X4 World;
    int HeightMapIndex;
    int DiffuseMapIndex;
    int NormalMapIndex;
    int LODLevel;
    DirectX::XMFLOAT2 UVOffset;
    DirectX::XMFLOAT2 UVScale;
};

class TerrainQuadTree
{
public:
    TerrainQuadTree();
    ~TerrainQuadTree();

    void Initialize(float terrainWorldSize, float terrainMaxHeight, float fovY, float screenHeight);

    void SelectTiles(
        const DirectX::XMFLOAT3& cameraPos,
        const DirectX::BoundingFrustum& worldFrustum,
        std::vector<TerrainTile>& outTiles);

    float GetTerrainSize() const { return mTerrainSize; }
    float GetTerrainHeight() const { return mTerrainHeight; }

    static int GetTextureIndex(int level, int nodeX, int nodeZ);

private:
    bool IsBlockVisible(float minX, float minZ, float maxX, float maxZ,
                        const DirectX::BoundingFrustum& frustum);

private:
    float mTerrainSize = 512.0f;
    float mTerrainHeight = 150.0f;
    
    float mFovY = 0.25f * 3.14159f;
    float mScreenHeight = 720.0f;
    
    static const int NUM_LEVELS = 3;
    float mLevelDistance[NUM_LEVELS] = { 1000.0f, 300.0f, 100.0f };
};

struct TerrainTextureInfo
{
    static std::wstring GetHeightMapPath(int level, int nodeX, int nodeZ);
    static std::wstring GetDiffuseMapPath(int level, int nodeX, int nodeZ);
    static std::wstring GetNormalMapPath(int level, int nodeX, int nodeZ);
};
