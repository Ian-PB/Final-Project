#pragma once
#include "Chunk.h"
#include <thread>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <memory>

#include "Lighting.h"

class World
{
// Needs to be before the getChunks function
private:
	static const int WIDTH = 8;
	static const int HEIGHT = 6;
	static const int DEPTH = 8;

public:
	World();
	~World();

	void Init(int t_seed);
	void InitColliders();
	void Draw();
	void Update();

	Vector3 GetDimensions() const { return { WIDTH, HEIGHT, DEPTH }; }
	Vector3 GetSizeDimensions() const;
	const Chunk& GetChunk(int x, int y, int z) const { return chunks[x][y][z]; }
	Chunk& GetChunkFromWorldPos(Vector3 t_pos);
	std::vector<Chunk*> GetAllChunks();
	std::vector<Chunk*> GetChunksInBounds(BoundingBox t_bounds);

	int GetChunkIndexFromWorldPos(Vector3 t_pos);
	int GetFlatIndex(int x, int y, int z) { return (x * (HEIGHT * DEPTH) + y * DEPTH + z); }

	// World editting
	void EditSphere(Vector3 t_pos, float t_radius, bool destroy = true);
	void EmptyWorldGen();

	void QueueChunkChangeAtPos(Vector3 t_pos);

	void SetSeed(int t_seed);
	static int GetSeed() { return seed; }

	void SetSurfaceLevel(float t_surfaceLevel) { surfaceLevel = t_surfaceLevel; }
	float GetSurfaceLevel() const { return surfaceLevel; }

private:
	void UpdateAllChunks();

	// World Gen TEMP
	void NoiseWorldGen();
	void TestWorldGen();

	// World Dimensions
	int totalChunks = 0;
	Chunk chunks[WIDTH][HEIGHT][DEPTH];

	// Surface Level
	void RandomizeSurfaceLevel();
	const float MIN_SURFACE_LEVEL = -0.5f;
	const float MAX_SURFACE_LEVEL = 0.2f;
	float surfaceLevel = 0.0f;

	bool completeRebuild = false;

	// Noise (FastNoiseLite is a library I added)
	void UpdateAllDensities();
	std::shared_ptr<BaseNoise> noise;
	static int seed;

	// Multi-threading
	void WorkerLoop();
	int amountOfThreads = 0;
	std::vector<std::thread> workers;

	inline static constexpr int MAX_CHUNKS_UPDATED_PER_FRAME = 9;
	std::queue<int> chunksThatNeedWork;
	std::queue<int> chunksNeedingNewModel;
	std::mutex jobMutex;					// Protects the ongoing queue
	std::mutex jobFinishedMutex;			// Protects the finished queue
	std::condition_variable jobCondition;	// Threads wait for this to continue working

	std::atomic<bool> stopWorkers = false;
	std::atomic<int> jobsRemaining = 0;

	Light& light;

	void KeyboardInputs();

	friend class PauseMenu;
};