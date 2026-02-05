#include "Engine/Animation/FbxImportUtils.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Quaternion.hpp"
#include "Engine/Animation/Skeleton.hpp"
#include "Engine/Core/Vertex_PCU.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include <fbxsdk.h>

#if defined(_DEBUG)
#pragma comment (lib, "fbxsdk/debug/libfbxsdk.lib")
#else
#pragma comment (lib, "fbxsdk/release/libfbxsdk.lib")
#endif

//Notes about FBX animation classes
/*
* Animstack -> layer that contains a "clip" underneath
* Animlayers -> "clip"
* FBxAnimCurve -> channel
*/


//--------------------------------------------------------------------------------------------
// 
// Forward declaration of helper functions for importing
// 
//--------------------------------------------------------------------------------------------
// Skeleton + joint functions
void	ProcessSkeleton(FbxNode* rootNode, Skeleton& skeleton);
void	ProcessSkeletonNode(FbxNode* jointNode, Skeleton& skeleton);

//mesh/vertex import functions
void	ProcessMesh(FbxNode* rootNode, SkeletalMesh& mesh, FbxGeometryConverter& converter, float scale, bool withMorphTargets);
void	ProcessVertexPositions(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts);
void	ProcessPolygons(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts);
void	ProcessJointWeights(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts);
void	ProcessMorphTargets(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts);
void	ProcessUVForVert(FbxMesh* fbxMesh, SkeletalMesh& mesh, int controlPointIndex, int polygonIndex, int polygonVertIndex, int vertexIndex);

//animation functions
bool	ImportAnimations(char const* fileName, std::vector<AnimationClip*>& out_AnimClips, Skeleton const& skeleton, FbxScene* scene);

//general helpers
double	GetSceneFPS(FbxScene* scene);
Mat44	FbxMatrixToMat44( FbxAMatrix const& fbxMatrix );
Vec2	GetUVsForFbxUVs(FbxVector2 UVs);
bool	InitializeFbxSDK(char const* fileName, FbxManager** manager, FbxScene** scene, FbxImporter** importer);
void	DestroyFbxSDK(FbxManager* manager, FbxImporter* importer);

//--------------------------------------------------------------------------------------------
// Main import functions
//--------------------------------------------------------------------------------------------
bool ImportSkeleton(char const* fileName, Skeleton& out_Skeleton)
{
	FbxManager* manager		= nullptr;
	FbxScene* scene			= nullptr;
	FbxImporter* importer	= nullptr;

	if(!InitializeFbxSDK(fileName, &manager, &scene, &importer))
	{
		ERROR_AND_DIE("Failed to initialize Fbx SDK!");
	}

	ProcessSkeleton(scene->GetRootNode(), out_Skeleton);

	DestroyFbxSDK(manager, importer);

	return true;
}

//--------------------------------------------------------------------------------------------
bool ImportSkeletalMesh(char const* fileName,SkeletalMesh& out_Mesh, float scale, bool withMorphTargets)
{
	FbxManager* manager		= nullptr;
	FbxScene* scene			= nullptr;
	FbxImporter* importer	= nullptr;

	if(!InitializeFbxSDK(fileName, &manager, &scene, &importer))
	{
		ERROR_RECOVERABLE("Failed to initialize Fbx SDK!");
		return false;
	}

	FbxGeometryConverter geoConverter(manager);
	ProcessMesh(scene->GetRootNode(), out_Mesh, geoConverter, scale, withMorphTargets);

	DestroyFbxSDK(manager, importer);

	return true;
}

//--------------------------------------------------------------------------------------------
bool ImportAnimationClips(char const* fileName, std::vector<AnimationClip*>& out_AnimClips, Skeleton const& skeleton)
{
	FbxManager* manager		= nullptr;
	FbxScene* scene			= nullptr;
	FbxImporter* importer	= nullptr;

	if(!InitializeFbxSDK(fileName, &manager, &scene, &importer))
	{
		ERROR_RECOVERABLE("Failed to initialize Fbx SDK!");
		return false;
	}

	//Temp hack, this file is already loaded in the clips we passed in we need to have a better solution
	for (size_t i = 0; i < out_AnimClips.size(); i++)
	{
		AnimationClip* clip = out_AnimClips[i];
		if (strcmp(fileName, clip->GetName().c_str()) == 0)
		{
			DestroyFbxSDK(manager, importer);
			return false; 
		}
	}

	ImportAnimations(fileName, out_AnimClips, skeleton, scene);

	DestroyFbxSDK(manager, importer);

	return true;
}

//--------------------------------------------------------------------------------------------
// 
// Start Implementations of helper functions
// 
//--------------------------------------------------------------------------------------------
void ProcessMeshNode(FbxNode* node, SkeletalMesh& mesh, FbxGeometryConverter& converter, bool withMorphTargets)
{
	FbxNodeAttribute* attribute = node->GetNodeAttribute();
	if (attribute && attribute->GetAttributeType() == FbxNodeAttribute::eMesh)
	{
		FbxMesh* fbxMesh = (FbxMesh*)converter.Triangulate(attribute, true);
		int currentNumVerts = (int)mesh.m_verts.size();

		ProcessVertexPositions(fbxMesh, mesh, currentNumVerts);
		ProcessPolygons(fbxMesh, mesh, currentNumVerts);
		ProcessJointWeights(fbxMesh, mesh, currentNumVerts);
		//this should only be if we are wanting to do this
		//controled by some kind of import option.
		if (withMorphTargets)
		{
			ProcessMorphTargets(fbxMesh, mesh, currentNumVerts);
		}
	}

	for (int i = 0; i < node->GetChildCount(); i++)
	{
		FbxNode* child = node->GetChild(i);
		ProcessMeshNode(child, mesh, converter, withMorphTargets);
	}
}

//--------------------------------------------------------------------------------------------
void ProcessMesh(FbxNode* rootNode, SkeletalMesh& mesh, FbxGeometryConverter& converter, float scale, bool withMorphTargets)
{
	//Fbx is x-right, y-up, z-fwd
	//engine is x-fwd, y-left, z-up
	Vec3 basisVectors[3] = { Vec3(0.f, 0.f, 1.f), Vec3(1.f, 0.f, 0.f), Vec3(0.f, 1.f, 0.f) };
	//Vec3 basisVectors[3] = { Vec3(0.f, 1.f, 0.f), Vec3(1.f, 0.f, 0.f), Vec3(0.f, 0.f, 1.f) };

	Mat44 conversionMatrix;
	conversionMatrix.SetIJK3D(basisVectors[0], basisVectors[1], basisVectors[2]);

	//for (int i = 0; i < rootNode->GetChildCount(); i++)

	for (int i = 0; i < rootNode->GetChildCount(); i++)
	{
		FbxNode* node = rootNode->GetChild(i);

		ProcessMeshNode(node, mesh, converter, withMorphTargets);
	}

	Mat44 scaleMat = Mat44::CreateUniformScale3D(scale);

	TransformVertexArray3D(mesh.m_verts, conversionMatrix.GetOrthonormalInverse());

	for (int i = 0; i < (int)mesh.m_verts.size(); i++)
	{
		mesh.m_verts[i].m_position = scaleMat.TransformPosition3D(mesh.m_verts[i].m_position);
	}

	if (withMorphTargets)
	{
		mesh.TransformMorphTargets(conversionMatrix.GetOrthonormalInverse());
		mesh.TransformMorphTargets(scaleMat);
		mesh.ConvertVertsToMorphFormat();
	}
}

//--------------------------------------------------------------------------------------------
void ProcessJointWeights(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts)
{
	//automatically set joint weights to one of the mesh
	if (mesh.GetSkeleton()->GetNumJoints() == 1)
	{
		mesh.SetAllVertWeightsForJoint(1.f, mesh.GetSkeleton()->FindJointIndexByName(DEFAULT_JOINT_NAME));
		return;
	}

	int skinCount = fbxMesh->GetDeformerCount(FbxDeformer::eSkin);

	for (int i = 0; i != skinCount; i++)
	{
		FbxSkin* skin = (FbxSkin*) fbxMesh->GetDeformer(i, FbxDeformer::eSkin);
		int clusterCount = skin->GetClusterCount();

		for (int j = 0; j != clusterCount; j++)
		{
			FbxCluster* cluster = skin->GetCluster(j);
			int indexCount	= cluster->GetControlPointIndicesCount();
			int* indices	= cluster->GetControlPointIndices();
			double* weights = cluster->GetControlPointWeights();

			for (int k = 0; k < indexCount; k++)
			{
				int vertIndex = indices[k] + currentNumVerts;
				Vertex_Skinned& currentVert = mesh.m_verts[vertIndex];
				for (int l = 0; l < MAX_BOUND_JOINTS; l++)
				{
					if (currentVert.m_jointIndex[l] == INVALID_JOINT_INDEX)
					{
						currentVert.m_jointIndex[l] = (uint8_t)mesh.m_skeleton->FindJointIndexByName(cluster->GetLink()->GetName());
						currentVert.m_jointWeights[l] = (float)weights[k];
						break;
					}
				}
			}
		}
	}
}

//--------------------------------------------------------------------------------------------
void ProcessMorphTargets(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts)
{
	UNUSED(currentNumVerts);
	int morphTargetCount = fbxMesh->GetDeformerCount(FbxDeformer::eBlendShape);

	for (int morphTargetIndex = 0; morphTargetIndex < morphTargetCount; morphTargetIndex++)
	{
		FbxBlendShape* blendShape = (FbxBlendShape*)fbxMesh->GetDeformer(morphTargetIndex, FbxDeformer::eBlendShape);
		int morphTargetChannelCount = blendShape->GetBlendShapeChannelCount();

		for (int channelIndex = 0; channelIndex < morphTargetChannelCount; channelIndex++)
		{
			FbxBlendShapeChannel* morphTargetChannel = blendShape->GetBlendShapeChannel(channelIndex);
			//see if we already have a morph target of this name
			MorphTarget newMorphTarget(morphTargetChannel->GetName(), mesh.GetNumVerts());

			FbxShape* shape = morphTargetChannel->GetTargetShape(0);
			FbxVector4* shapeControlPoints	= shape->GetControlPoints();


			//morph target vertex positions
			int controlPointCount = shape->GetControlPointsCount();
			for (int i = 0; i < controlPointCount; i++)
			{
				FbxVector4 shapePosition = shapeControlPoints[i];
				newMorphTarget.m_vertexPositions[i] = Vec3((float)shapePosition[0], (float)shapePosition[1], (float)shapePosition[2]);
			}


			//Morph target normals
			FbxLayer const* layer = shape->GetLayer(0);
			FbxLayerElement const* layerElement = layer->GetLayerElementOfType(FbxLayerElement::eNormal);

			int numPolygons = fbxMesh->GetPolygonCount();

			FbxLayerElementArrayTemplate<FbxVector4>& normalArray = ((FbxLayerElementTemplate<FbxVector4>*) layerElement)->GetDirectArray();
			for (int polyIdx = 0; polyIdx < numPolygons; polyIdx++)
			{
				int numVertsInPolygon = fbxMesh->GetPolygonSize(polyIdx);
				//for (int j = numVertsInPolygon - 1; j >= 0; j--) //reverse wind
				for (int j = 0; j < numVertsInPolygon; j++)
				{
					int controlPointIndex = fbxMesh->GetPolygonVertex(polyIdx, j);
					FbxVector4 normal = normalArray.GetAt(controlPointIndex);

					newMorphTarget.m_vertexNormals[controlPointIndex] = Vec3(float(normal[0]), float(normal[1]), float(normal[2]));
				}
			}

			mesh.AddMorphTarget(newMorphTarget);
		}
	}
}



//--------------------------------------------------------------------------------------------
void ProcessVertexPositions(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts)
{
	int numVerts = fbxMesh->GetControlPointsCount();
	mesh.m_verts.resize(currentNumVerts + numVerts);

	for (int k = 0; k < numVerts; k++)
	{
		FbxVector4 vertPos = fbxMesh->GetControlPointAt(k);
		Vec3 pos((float)vertPos[0],(float)vertPos[1],(float)vertPos[2]);

		mesh.m_verts[k + currentNumVerts].m_position = pos;
	}
}

//--------------------------------------------------------------------------------------------
void ProcessPolygons(FbxMesh* fbxMesh, SkeletalMesh& mesh, int currentNumVerts)
{
	int numPolygons = fbxMesh->GetPolygonCount();
	for (int polyIdx = 0; polyIdx < numPolygons; polyIdx++)
	{
		int numVertsInPolygon = fbxMesh->GetPolygonSize(polyIdx);
		//for (int j = numVertsInPolygon - 1; j >= 0; j--) //reverse wind
		for (int j = 0; j < numVertsInPolygon; j++)
		{
			int controlPointIndex = fbxMesh->GetPolygonVertex(polyIdx, j);
			int vertIndex = currentNumVerts + controlPointIndex;
			ProcessUVForVert(fbxMesh, mesh, controlPointIndex, polyIdx, j, vertIndex);

			FbxVector4 normal;
			fbxMesh->GetPolygonVertexNormal(polyIdx, j, normal);

			mesh.m_verts[vertIndex].m_normal = Vec3((float)normal[0], (float)normal[1], (float)normal[2]);

			mesh.m_indices.push_back(vertIndex);
		}
	}
}

//--------------------------------------------------------------------------------------------
void ProcessUVForVert(FbxMesh* fbxMesh, SkeletalMesh& mesh, int controlPointIndex, int polygonIndex, int polygonVertIndex, int vertexIndex)
{
	//assume only one texture coord 
	//-- if wanting to support more textures with different UVs per texture will have to change in future
	FbxGeometryElementUV* geoUV = fbxMesh->GetElementUV(0);
	if (!geoUV)
	{
		return; //error?
	}

	Vertex_Skinned& vert = mesh.m_verts[vertexIndex];
	FbxGeometryElement::EMappingMode mapMode = geoUV->GetMappingMode();
	if (mapMode == FbxGeometryElement::eByControlPoint)
	{
		switch(geoUV->GetReferenceMode())
		{
			//only these two modes are supported in this engine
			case FbxGeometryElement::eDirect:
			{
				FbxVector2 UVs = geoUV->GetDirectArray().GetAt(controlPointIndex);
				vert.m_uvTexCoords = GetUVsForFbxUVs(UVs);
				break;
			}
			case FbxGeometryElement::eIndexToDirect:
			{
				int id = geoUV->GetIndexArray().GetAt(controlPointIndex);
				FbxVector2 UVs = geoUV->GetDirectArray().GetAt(id);
				vert.m_uvTexCoords = GetUVsForFbxUVs(UVs);
				break;
			}
			default:
			{
				break;
			}
		}
	}
	else if (mapMode == FbxGeometryElement::eByPolygonVertex)
	{
		int texturUVIdx = fbxMesh->GetTextureUVIndex(polygonIndex, polygonVertIndex);
		FbxVector2 UVs = geoUV->GetDirectArray().GetAt(texturUVIdx);
		vert.m_uvTexCoords = GetUVsForFbxUVs(UVs);
	}
	else
	{
		//display error?
	}
}



//--------------------------------------------------------------------------------------------
//split this function into more functions for readability
bool ImportAnimations(char const* fileName, std::vector<AnimationClip*>& out_AnimClips, Skeleton const& skeleton, FbxScene* scene)
{
	double animationFramesPerSecond = GetSceneFPS(scene);

	//fbx files can have more than one animation but for now just extract a single one
	int numAnims = scene->GetSrcObjectCount<FbxAnimStack>();
	int animStackToExtract = numAnims - 1;
	
	FbxAnimStack* animStack = scene->GetSrcObject<FbxAnimStack>(animStackToExtract);
		
	scene->SetCurrentAnimationStack(animStack);
	//stacks can have more than 1 anim layer, for now just support importing a single layer
	FbxAnimLayer* animLayer = animStack->GetMember<FbxAnimLayer>(0);

	if (!animLayer) { return false; }

	FbxTimeSpan animTimeSpan	= animStack->GetLocalTimeSpan();
	FbxTime startTime			= animTimeSpan.GetStart();
	FbxTime endTime				= animTimeSpan.GetStop();

	double	clipDurationSeconds = endTime.GetSecondDouble() - startTime.GetSecondDouble();
	int		numKeyFrames		= int(animationFramesPerSecond * clipDurationSeconds);

	AnimationClip* newClip = new AnimationClip(skeleton, float(animationFramesPerSecond), numKeyFrames, (float)clipDurationSeconds, Stringf("%s", fileName).c_str());

	FbxNode* rootNode = scene->GetRootNode();
	for (int j = 0; j < numKeyFrames; j++)
	{
		AnimationSample newSample(skeleton.GetNumJoints());

		for (int k = 0; k < scene->GetNodeCount(); k++)
		{
			FbxNode* childNode = scene->GetNode(k);
			FbxNodeAttribute* nodeAttrib = childNode->GetNodeAttribute();

			if (nodeAttrib && nodeAttrib->GetAttributeType() != FbxNodeAttribute::eSkeleton || childNode == rootNode)
			{
				continue;
			}
			int jointIndex = skeleton.FindJointIndexByName(childNode->GetName());
			if (jointIndex == INVALID_JOINT_INDEX)
			{
				continue;
			}

			JointPose keyJointPose;
			FbxTime time;
			time.SetFrame(j, scene->GetGlobalSettings().GetTimeMode()); // will need to make sure this matches global time settings
			FbxAMatrix localTransform = childNode->EvaluateLocalTransform(time);
			FbxQuaternion rotation = localTransform.GetQ();
			FbxVector4 translation = localTransform.GetT();

			keyJointPose.m_rotation = Quaternion((float)rotation[0], (float)rotation[1], (float)rotation[2], (float)rotation[3]);
			keyJointPose.m_rotation.Normalize();
			//temp fix for local poses not coming correctly from the local transform function
			//#Todo clean this function
			float scaleVal = 1.f;
			if (skeleton.m_joints[jointIndex].m_parentIndex != INVALID_JOINT_INDEX)
			{
				scaleVal = 100.f;
			}
			keyJointPose.m_translation = Vec3((float)translation[0], (float)translation[1], (float)translation[2]) / scaleVal;

			newSample.m_skeletonPose[jointIndex] = keyJointPose;
		}

		newClip->InsertSampleAtKeyFrame(newSample, j);
	}

	out_AnimClips.push_back(newClip);

	return true;
}

//--------------------------------------------------------------------------------------------
double GetSceneFPS(FbxScene* scene)
{
	FbxTime::EMode timeMode = scene->GetGlobalSettings().GetTimeMode();
	return FbxTime::GetFrameRate(timeMode);
}

//--------------------------------------------------------------------------------------------
Mat44 FbxMatrixToMat44(FbxAMatrix const& fbxMatrix)
{
	Mat44 returnMatrix;

	FbxDouble4 translation = fbxMatrix.GetT();
	FbxQuaternion rotation = fbxMatrix.GetQ();
	Quaternion myRotation((float)rotation[0], (float)rotation[1],(float)rotation[2],(float)rotation[3]);

	Mat44 transformMat = Mat44::CreateTranslation3D(Vec3( (float)translation[0], (float)translation[1], (float)translation[2] ));
	returnMatrix = myRotation.GetMatrixRepresentation();
	transformMat.Append(returnMatrix);

	return transformMat;
}

//--------------------------------------------------------------------------------------------
Vec2 GetUVsForFbxUVs(FbxVector2 UVs)
{
	Vec2 result;
	result.x = (float)UVs[0];
	result.y = (float)UVs[1];

	return result;
}


//--------------------------------------------------------------------------------------------
void ProcessSkeleton(FbxNode* rootNode, Skeleton& skeleton)
{
	for (int i = 0; i < rootNode->GetChildCount(); i++)
	{
		ProcessSkeletonNode(rootNode->GetChild(i), skeleton);
	}
}

//--------------------------------------------------------------------------------------------
void ProcessSkeletonNode(FbxNode* jointNode,Skeleton& skeleton)
{
	FbxNodeAttribute* attrib = jointNode->GetNodeAttribute();
	if (attrib && attrib->GetAttributeType() == FbxNodeAttribute::eSkeleton)
	{
		FbxSkeleton* skeletonNode = (FbxSkeleton*)jointNode->GetNodeAttribute();

		if (skeleton.FindJointIndexByName(jointNode->GetName()) != INVALID_JOINT_INDEX)
		{
			ERROR_RECOVERABLE("Could not import skeleton!");
		}

		Joint newJoint;
		newJoint.m_name = jointNode->GetName();
		newJoint.m_invBindPose = FbxMatrixToMat44(jointNode->EvaluateGlobalTransform()).GetOrthonormalInverse();
		if (skeletonNode->IsSkeletonRoot())
		{
			newJoint.m_parentIndex = INVALID_JOINT_INDEX;
		}
		else
		{
			newJoint.m_parentIndex = skeleton.FindJointIndexByName(jointNode->GetParent()->GetName());
		}

		skeleton.m_joints.push_back(newJoint);
	}

	//process child joints
	for (int i = 0; i < jointNode->GetChildCount(); i++)
	{
		ProcessSkeletonNode(jointNode->GetChild(i), skeleton);
	}
}

//--------------------------------------------------------------------------------------------
bool InitializeFbxSDK(char const* fileName, FbxManager** manager, FbxScene** scene,FbxImporter** importer)
{
	//consdier making this a function "Initialize FBXSDK"
	*manager = FbxManager::Create();

	FbxIOSettings* ios = FbxIOSettings::Create((*manager), IOSROOT);
	(*manager)->SetIOSettings(ios);

	*scene = FbxScene::Create((*manager), "myScene");
	*importer = FbxImporter::Create((*manager), "");

	if (!(*importer)->Initialize(fileName, -1, (*manager)->GetIOSettings()))
	{
		return false;
	}

	(*importer)->Import(*scene);
	//convert units to meters (fbx is cm by default)
	FbxAxisSystem axis(FbxAxisSystem::EUpVector::eZAxis, FbxAxisSystem::EFrontVector::eParityEven, FbxAxisSystem::ECoordSystem::eRightHanded);
	FbxGeometryConverter geoConverter(*manager);
	FbxSystemUnit::m.ConvertScene(*scene);
	axis.ConvertScene(*scene);

	return true;
}

//--------------------------------------------------------------------------------------------
void DestroyFbxSDK(FbxManager* manager,FbxImporter* importer)
{
	importer->Destroy();
	manager->Destroy();
}
