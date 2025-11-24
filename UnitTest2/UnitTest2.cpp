#include "pch.h"
#include "CppUnitTest.h"
#include "../psd9/FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest2
{
	TEST_CLASS(UnitTest2)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			int n = 4;
			counterBFS = 0;

			adjMatrix = new int* [n];
			for (int i = 0; i < n; i++)
				adjMatrix[i] = new int[n];

			adjMatrix[0][0] = 0; adjMatrix[0][1] = 1; adjMatrix[0][2] = 0; adjMatrix[0][3] = 0;
			adjMatrix[1][0] = 1; adjMatrix[1][1] = 0; adjMatrix[1][2] = 1; adjMatrix[1][3] = 0;
			adjMatrix[2][0] = 0; adjMatrix[2][1] = 1; adjMatrix[2][2] = 0; adjMatrix[2][3] = 1;
			adjMatrix[3][0] = 0; adjMatrix[3][1] = 0; adjMatrix[3][2] = 1; adjMatrix[3][3] = 0;

			BFS(0, n);

			Assert::AreEqual(1, bfs_num[0]);
			Assert::AreEqual(2, bfs_num[1]);
			Assert::AreEqual(3, bfs_num[2]);
			Assert::AreEqual(4, bfs_num[3]);
		}
	};
}
