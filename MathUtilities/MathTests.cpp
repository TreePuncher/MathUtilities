#include "BuildSettings.hpp"
#include "MathUtilities.hpp"
#include <chrono>
#include <print>

using namespace FlexKit;


void DotProductTest()
{
	float3 v0{ 0, 1, 0 };
	float3 v1{ 0, 0, 1 };

	float res = v0.dot(v1);
	int c = 0;
}


void CrossProductTest()
{
	float3 x;
	x.x = 1;
	x.y = 0;
	x.z = 0;

	float3 y;
	y.x = 0;
	y.y = 1;
	y.z = 0;

	float3 z = x.cross(y);
	float3 mz = y.cross(x);

	float3 x1 = y.cross(z);
	float3 y1 = z.cross(x);

	auto f0 = x1.dot(z);
	auto f1 = y1.dot(x);

	int c = 0;
}

void MatrixMulTest()
{
	float4x4 m{
		1, 0, 0, 0, 
		0, 2, 0, 0, 
		0, 0, 3, 0,
		0, 0, 0, 4
	};

	float4 v{ 1, 1, 1, 1 };

	auto res = m * v;

	int c = 0;
}

void MatrixTransformTest()
{
	float r = 45;
	auto m =  ScaleMatrix({ 10, 10, 10 }) * Quaternion2Matrix(Quaternion(0, r, r));

	float4 v{ 1, 0, 1, 1 };
	float3 res = m * v;
	auto comparison = float3{ 10, 10, 10 } * (Quaternion(0, r, r) * float3(1, 0, 1));

	int c = 0;
}


int main(const int argsN, const char* argsV[])
{
	DotProductTest();
	CrossProductTest();
	MatrixMulTest();
	MatrixTransformTest();
	
	return 0;
}