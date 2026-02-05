#include "Engine/Animation/AnimBlendUtils.hpp"
#include "Engine/Animation/Skeleton.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Triangle.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Core/DevConsole.hpp"

//--------------------------------------------------------------------------------------------
AnimationSample BlendPoses1D(std::vector<AnimationSample> const& clipSamples, std::vector<float> const& blendPositions, float blendParameter)
{
	//find clip samples adjacent to the blend factor
	int sampleIndex1 = 0;
	int sampleIndex2 = 0;
	float blendFraction = 0.f;
	//for now assumes that blend posisions are in order of increasing magnitude
	for (int i = 1; i < (int)blendPositions.size(); i++)
	{
		if (blendPositions[i] >= blendParameter)
		{
			sampleIndex1 = i - 1;
			sampleIndex2 = i;

			blendFraction = (blendParameter - blendPositions[i - 1]) / (blendPositions[i] - blendPositions[i - 1]);

			break;
		}
	}

	AnimationSample const& sample1 = clipSamples[sampleIndex1];
	AnimationSample const& sample2 = clipSamples[sampleIndex2];

	return BlendPoses(sample1, sample2, blendFraction);
}

//--------------------------------------------------------------------------------------------
AnimationSample BlendPosesPartial(AnimationSample const& regularPose, AnimationSample const& partialPose, std::vector<float> const& blendMask)
{
	//#ToDo make sure number of samples and blend mask size are equal
	//error if not

	int numJoints = regularPose.GetNumJointPoses();
	AnimationSample blendedSample(numJoints);

	for (int i = 0; i < numJoints; i++)
	{
		JointPose const& regularJoint = regularPose.m_skeletonPose[i];
		JointPose const& partialJoint = partialPose.m_skeletonPose[i];

		blendedSample.m_skeletonPose[i] = JointPose::InterpolatePose(regularJoint, partialJoint, blendMask[i]);
	}

	return blendedSample;
}

//--------------------------------------------------------------------------------------------
AnimationSample TrianglularBlend2D(std::vector<AnimationSample> const& clipSamples, Triangle const& blendPositions, Vec2 blendParameter)
{
	Vec3 blendFactors = GetBarycentricCoordinateAtPoint(blendPositions.pointA, blendPositions.pointB, blendPositions.pointC, blendParameter);

	int numJoints = clipSamples[0].GetNumJointPoses();
	AnimationSample blendedSample(numJoints);

	std::vector<float> blendWeights;
	blendWeights.resize(3);
	blendWeights[0] = blendFactors.x;
	blendWeights[1] = blendFactors.y;
	blendWeights[2] = blendFactors.z;

	std::vector<Quaternion> jointRotations;
	jointRotations.resize(3);

	for (int i = 0; i < numJoints; i++)
	{
		JointPose blendedJointPose;
		JointPose const& clip1Pose = clipSamples[0].m_skeletonPose[i];
		JointPose const& clip2Pose = clipSamples[1].m_skeletonPose[i];
		JointPose const& clip3Pose = clipSamples[2].m_skeletonPose[i];

		jointRotations[0] = clip1Pose.m_rotation;
		jointRotations[1] = clip2Pose.m_rotation;
		jointRotations[2] = clip3Pose.m_rotation;


		blendedJointPose.m_translation = blendFactors.x * clip1Pose.m_translation + blendFactors.y * clip2Pose.m_translation + blendFactors.z * clip3Pose.m_translation;
		blendedJointPose.m_rotation = CalculateWeightedAverage(jointRotations, blendWeights);

		blendedSample.m_skeletonPose[i] = blendedJointPose;
	}

	return blendedSample;
}

//--------------------------------------------------------------------------------------------
AnimationSample BlendPosesAdditive(AnimationSample const& targetPose, AnimationSample const& differencePose)
{
	int numJoints = targetPose.GetNumJointPoses();
	AnimationSample blendedPose(numJoints);

	for (int i = 0; i < numJoints; i++)
	{
		//calculate added matrix A = differencePoseT * targetPoseT;
		JointPose const& differenceJoint	= differencePose.m_skeletonPose[i];
		JointPose const& targetJoint		= targetPose.m_skeletonPose[i];

		JointPose addedPose;
		addedPose.m_rotation	=  differenceJoint.m_rotation * targetJoint.m_rotation;
		addedPose.m_translation = targetJoint.m_translation;// +differenceJoint.m_translation;

		blendedPose.m_skeletonPose[i] = addedPose;
	}

	return blendedPose;
}

//--------------------------------------------------------------------------------------------
AnimationSample BlendPoses2D(std::vector<AnimationSample> const& clipSamples, std::vector<Vec2> const& blendPositions, Vec2 blendParameter)
{
	std::vector<Triangle> blendTriangulation = Triangulate_BowerWatson(blendPositions);
	//determine triangle that we are in
	int triIndex = -1;
	for (int i = 0; i < (int)blendTriangulation.size(); i++)
	{
		Triangle const& triangle = blendTriangulation[i];
		if (IsPointInsideTriangle(blendParameter, triangle))
		{
			triIndex = i;
			break;
		}
	}

	//if our blend parameter is outside our triangulation
	//find nearest one and use that with a clamped blendParameter
	if (triIndex == -1)
	{
		float nearestDistSqrd = -1.f;
		for (int i = 0; i < (int)blendTriangulation.size(); i++)
		{
			Vec2 nearestPoint = GetNearestPointOnTriangle(blendParameter, blendTriangulation[i]);
			float distSqFromTriangle = GetDistanceSquared2D(nearestPoint, blendParameter);
			if (nearestDistSqrd > distSqFromTriangle || nearestDistSqrd == -1.f)
			{
				triIndex = i;
				nearestDistSqrd = distSqFromTriangle;
			}
		}
	}
	//clamp blend param to the triangle we are blending with
	blendParameter = GetNearestPointOnTriangle(blendParameter, blendTriangulation[triIndex]);

	std::vector<AnimationSample> clipsToBlend;
	clipsToBlend.resize(3);
	for (int i = 0; i < (int)clipSamples.size(); i++)
	{
		Vec2 blendFactorForClip = blendPositions[i];
		if (blendTriangulation[triIndex].pointA == blendFactorForClip)
		{
			clipsToBlend[0] = clipSamples[i];
		}
		else if (blendTriangulation[triIndex].pointB == blendFactorForClip)
		{
			clipsToBlend[1] = clipSamples[i];
		}
		else if (blendTriangulation[triIndex].pointC == blendFactorForClip)
		{
			clipsToBlend[2] = clipSamples[i];
		}
	}

	return TrianglularBlend2D(clipsToBlend, blendTriangulation[triIndex], blendParameter);
}

//--------------------------------------------------------------------------------------------
std::vector<Mat44> CalculateModelJointTransforms(AnimationSample const& sample, Skeleton const& skeleton)
{
	int numTransforms = skeleton.GetNumJoints();
	std::vector<Mat44> globalTransforms;
	globalTransforms.resize(numTransforms);

	for (int i = 0; i < numTransforms; i++)
	{
		Mat44 localTransform = sample.m_skeletonPose[i].GetLocalTransform();
		int parentIndex = skeleton.m_joints[i].m_parentIndex;

		if (skeleton.m_joints[i].m_parentIndex == INVALID_JOINT_INDEX)
		{
			globalTransforms[i] = localTransform;
		}
		else
		{
			//global transform =parentGlobalTransform * localTransform
			Mat44 globalTransform = globalTransforms[parentIndex];
			globalTransform.Append(localTransform);
			globalTransforms[i] = globalTransform;
		}
	}

	return globalTransforms;
}

//--------------------------------------------------------------------------------------------
Mat44 CalculateModelJointTransform(AnimationSample const& sample, Skeleton const& skeleton, int jointIndex)
{
	if (jointIndex == INVALID_JOINT_INDEX)
	{
		return Mat44();
	}

	return CalculateModelJointTransform(sample, skeleton, skeleton.GetParentIndex(jointIndex)).GetAppended(sample.m_skeletonPose[jointIndex].GetLocalTransform());
}

//--------------------------------------------------------------------------------------------
AnimationSample CalculateLocalPose(std::vector<Mat44> const& modelPose, Skeleton const& skeleton)
{
	AnimationSample localPose(skeleton.GetNumJoints());

	for (int i = 0; i < (int)modelPose.size(); i++)
	{
		JointPose jointPose;
		Joint const& joint = skeleton.m_joints[i];
		Mat44 const& modelTransform = modelPose[i];

		if (joint.m_parentIndex != INVALID_JOINT_INDEX)
		{
			Mat44 const& parentTransform = modelPose[joint.m_parentIndex];
			Mat44 parentInverse = parentTransform.GetOrthonormalInverse();

			Mat44 localTransform = parentInverse.GetAppended(modelTransform);

			jointPose.m_translation = localTransform.GetTranslation3D();
			jointPose.m_rotation = localTransform.GetRotation();
		}
		else
		{
			jointPose.m_translation = modelTransform.GetTranslation3D();
			jointPose.m_rotation = modelTransform.GetRotation();
		}

		localPose.m_skeletonPose[i] = jointPose;
	}

	return localPose;
}

//--------------------------------------------------------------------------------------------
//#Todo, check that we aren't trying to populate memeory that's not there
void GenerateSkinningPallete(std::vector<Mat44> const& globalPoseTransforms, Skeleton const& skeleton, Mat44* skinningPallete)
{
	for (int i = 0; i < skeleton.GetNumJoints(); i++)
	{
		Mat44 skinningMatrix = globalPoseTransforms[i];
		skinningMatrix.Append(skeleton.m_joints[i].m_invBindPose);
		skinningPallete[i] = skinningMatrix;
	}
}

//--------------------------------------------------------------------------------------------
Mat44 ExtractGlobalTransformForSocket(char const* jointSocketName, std::vector<Mat44> const& jointGlobalTransforms, Skeleton const& skeleton)
{
	Mat44 socketTransform;

	int jointSocketIndex = skeleton.FindJointSocketIndexByName(jointSocketName);
	if (jointSocketIndex == INVALID_JOINT_INDEX)
	{
		ERROR_RECOVERABLE("Tried to extract joint socket transform for socket that does not exist");
	}

	JointSocket const& jointSocket = skeleton.m_jointSockets[jointSocketIndex];
	int jointSocketParent = jointSocket.m_parentIndex;

	return jointGlobalTransforms[jointSocketParent];
}

//--------------------------------------------------------------------------------------------
Vec3 GetLookAtBasis(Mat44 const& transform, LookAtBasis basis)
{
	switch (basis)
	{
		case LookAtBasis::I_BASIS: return transform.GetIBasis3D();
		case LookAtBasis::J_BASIS: return transform.GetJBasis3D();
		case LookAtBasis::K_BASIS: return transform.GetKBasis3D();
		default: return transform.GetIBasis3D();
	}
}

//--------------------------------------------------------------------------------------------
Vec3 GetLeftBasis(Mat44& transform, LookAtBasis basis)
{
	switch (basis)
	{
	case LookAtBasis::I_BASIS: return transform.GetJBasis3D();
	case LookAtBasis::J_BASIS: return transform.GetKBasis3D();
	case LookAtBasis::K_BASIS: return transform.GetIBasis3D();
	default: return transform.GetIBasis3D();
	}
}

//--------------------------------------------------------------------------------------------
Vec3 GetUpBasis(Mat44& transform, LookAtBasis basis)
{
	switch (basis)
	{
	case LookAtBasis::I_BASIS: return transform.GetKBasis3D();
	case LookAtBasis::J_BASIS: return transform.GetIBasis3D();
	case LookAtBasis::K_BASIS: return transform.GetJBasis3D();
	default: return transform.GetIBasis3D();
	}
}

//--------------------------------------------------------------------------------------------
void ApplyLookAt(Mat44& transform, Vec3 target, LookAtBasis basis)
{
	Vec3 jointPos = transform.GetTranslation3D();
	Vec3 targetDir = (target - jointPos).GetNormalized();

	Vec3 forwardDir = GetLookAtBasis(transform, basis);

	float dot = DotProduct3D(forwardDir, targetDir);

	//if (dot > 0.9999f)
	//	return;

	Vec3 rotationAxis = CrossProduct3D(forwardDir, targetDir);
	rotationAxis.Normalize();
	float rotationAngle = acosf(dot);

	Quaternion rotation(rotationAxis, ConvertRadiansToDegrees(rotationAngle));

	Mat44 rotationMat = rotation.GetMatrixRepresentation();

	//transform.Append(rotationMat);
	//testing -- need to figure out how to use the right basis for look at
	//below example is kbasis

	//Vec3 transformed = rotationMat.TransformVectorQuantity3D(forwardDir);
	Vec3 transformed = targetDir;

	Vec3 leftBasis = GetLeftBasis(transform, basis);
	Vec3 UpBasis = GetUpBasis(transform, basis);

	transformed.Normalize();
	UpBasis -= GetProjectedOnto3D(UpBasis, transformed);
	UpBasis.Normalize();

	leftBasis -= GetProjectedOnto3D(leftBasis, UpBasis);
	leftBasis -= GetProjectedOnto3D(leftBasis, transformed);
	leftBasis.Normalize();

	switch (basis)
	{
	case LookAtBasis::I_BASIS:
		transform.SetIJK3D(transformed, leftBasis, UpBasis);
		break;
	case LookAtBasis::J_BASIS:
		transform.SetIJK3D(UpBasis, transformed, leftBasis);
		break;
	case LookAtBasis::K_BASIS:
		transform.SetIJK3D(leftBasis, UpBasis, transformed);
		break;
	}
}

//--------------------------------------------------------------------------------------------
//note this works only if targetPosition is in local space of the skeleton
//--------------------------------------------------------------------------------------------
void ApplyLookAtOnJoint(char const* jointName, Skeleton const& skeleton, AnimationSample const& sample, std::vector<Mat44>& globalPose, Vec3 targetPosition, LookAtBasis basis /*= K_BASIS*/)
{
	int jointIndex = skeleton.FindJointIndexByName(jointName);
	if (jointIndex == INVALID_JOINT_INDEX)
	{
		ERROR_RECOVERABLE("Tried to apply look at on a joint that doesn't exist!!");
	}

	Mat44& jointModelTransform = globalPose[jointIndex];

	ApplyLookAt(jointModelTransform, targetPosition, basis);

	//re-adjust global positions for joints that are part of the chain of this joint as the parent
	for (int i = jointIndex + 1; i < skeleton.GetNumJoints(); i++)
	{
		if (skeleton.IsJointAChildOf(i, jointIndex, true))
		{
			int parentIndex = skeleton.m_joints[i].m_parentIndex;
			Mat44 parentGlobal = globalPose[parentIndex];
			Mat44 localTransform = sample.m_skeletonPose[i].GetLocalTransform();
			parentGlobal.Append(localTransform);
			globalPose[i] = parentGlobal;
		}
	}
}

//--------------------------------------------------------------------------------------------
void TwoJointIK(char const* jointName, Skeleton const& skeleton, AnimationSample& sample, std::vector<Mat44>& globalPose, Vec3 targetPosition)
{
	int jointIndex = skeleton.FindJointIndexByName(jointName);

	if (jointIndex == INVALID_JOINT_INDEX)
	{
		g_theConsole->AddLine(DevConsole::ERROR, Stringf("Tried to run Two Joint IK solver on invalid joint: %s", jointName));
		return;
	}

	int parentIdx1 = skeleton.m_joints[jointIndex].m_parentIndex;
	int parentIdx2 = skeleton.m_joints[parentIdx1].m_parentIndex;

	Vec3 basePos = globalPose[parentIdx2].GetTranslation3D();
	Vec3 middleJointPos = globalPose[parentIdx1].GetTranslation3D();
	Vec3 endPos = globalPose[jointIndex].GetTranslation3D();

	Vec3 baseToMiddle	= middleJointPos - basePos;
	Vec3 baseToEnd		= endPos - basePos;
	Vec3 middleToEnd	= middleJointPos - endPos;
	Vec3 baseToTarget	= targetPosition - basePos;

	//we want to make the length of the chain equal to the length of the base joint to the target position
	float baseToMiddleLength	= baseToMiddle.GetLength();
	float middleToEndLength		= middleToEnd.GetLength();
	float baseToTargetLength	= baseToTarget.GetLength();

	float baseIntAngleDegrees	= GetAngleDegreesBetweenVectors3D(baseToEnd, baseToMiddle);
	float middleIntAngleDegrees = GetAngleDegreesBetweenVectors3D(baseToMiddle, middleToEnd);

	//law of cosines to compute desired angles
	float baseDesiredAngle = acosf(Clamp( 
		(middleToEndLength * middleToEndLength - baseToMiddleLength * baseToMiddleLength - baseToTargetLength * baseToTargetLength) / (-2.f * baseToMiddleLength * baseToTargetLength),
		-1.f, 1.f));

	float middleDesiredAngle = acosf(Clamp(
		(baseToTargetLength * baseToTargetLength - baseToMiddleLength * baseToMiddleLength - middleToEndLength * middleToEndLength) / (-2.f * baseToMiddleLength * middleToEndLength),
		-1.f, 1.f));

	Vec3 rotAxis = CrossProduct3D( baseToEnd, baseToMiddle );
	rotAxis.Normalize();

	//next rotate so the end reaches the target
	float finalAngleDegrees		= GetAngleDegreesBetweenVectors3D(baseToEnd, baseToTarget);
	Vec3 finalAxis = CrossProduct3D(baseToEnd, baseToTarget);
	finalAxis.Normalize();

	//rotate local rotations to be our desired angles so length of chain == length of base to target
	Quaternion baseRot		= globalPose[parentIdx2].GetRotation();
	Quaternion middleRot	= globalPose[parentIdx1].GetRotation();

	Quaternion r0(baseRot.GetInverse().GetRotatedVector(rotAxis), ConvertRadiansToDegrees(baseDesiredAngle) - baseIntAngleDegrees);
	Quaternion r1(middleRot.GetInverse().GetRotatedVector(rotAxis), ConvertRadiansToDegrees(middleDesiredAngle) - middleIntAngleDegrees);
	Quaternion r2(baseRot.GetInverse().GetRotatedVector(finalAxis), finalAngleDegrees);
	//twist is good, but need a way to determine what the best angle for it is??
	//Quaternion twist(baseRot.GetInverse().GetRotatedVector(baseToEnd.GetNormalized()), -90.f);

	//sample.m_skeletonPose[parentIdx2].m_rotation = sample.m_skeletonPose[parentIdx2].m_rotation * r2 * twist * r0;
	sample.m_skeletonPose[parentIdx2].m_rotation = sample.m_skeletonPose[parentIdx2].m_rotation * r2 * r0;
	sample.m_skeletonPose[parentIdx1].m_rotation = sample.m_skeletonPose[parentIdx1].m_rotation * r1;
}

//--------------------------------------------------------------------------------------------
void SolveIK_FABRIK(char const* jointName, Skeleton const& skeleton, AnimationSample& sample, std::vector<Mat44>& globalPose, Vec3 targetPosition, int chainLength, float distThreshold /*=.001*/, int maxIters /*=15*/, float alpha)
{
	int endEffectorIndex = skeleton.FindJointIndexByName(jointName);
	if (endEffectorIndex == INVALID_JOINT_INDEX)
	{
		g_theConsole->AddLine(DevConsole::ERROR, Stringf("Tried to run FABRIK solver on invalid joint: %s", jointName));
		return;
	}

	float maxChainDistance = 0.f;
	int curIndex = endEffectorIndex;
	int chainCount = 0;
	std::vector<int> chainIndices;
	chainIndices.push_back(curIndex);
	while (chainCount < chainLength)
	{
		int parentIndex = skeleton.GetParentIndex(curIndex);
		//if we pass in a chain length that goes back further than the root
		//just limit the solver to go back to that root bone
		//should throw error or just do this?
		if (parentIndex == INVALID_JOINT_INDEX)
		{
			chainLength = chainCount;
			break;
		}
		maxChainDistance += GetDistance3D(globalPose[curIndex].GetTranslation3D(), globalPose[parentIndex].GetTranslation3D());
		curIndex = parentIndex;
		chainIndices.push_back(curIndex);
		chainCount++;
	}
	int rootIndex = curIndex;

	//determine if we can reach the target
	float distToRoot = GetDistance3D(targetPosition, globalPose[rootIndex].GetTranslation3D());
	if (distToRoot > maxChainDistance) { return; }

	//if we can, perform the IK solver
	float endEffectorDistance = GetDistance3D(targetPosition, globalPose[endEffectorIndex].GetTranslation3D());
	Vec3 initialRootPos = globalPose[rootIndex].GetTranslation3D();

	int numIter = 0;
	while (endEffectorDistance > distThreshold && numIter < maxIters)
	{
		//backward pass
		globalPose[endEffectorIndex].SetTranslation3D(targetPosition);
		for (int i = 0; i < (int)chainIndices.size() - 1; i++)
		{
			int myIndex = chainIndices[i];
			int parentIndex = skeleton.GetParentIndex(myIndex);
			float maxJointDist = sample.m_skeletonPose[myIndex].GetLocalTransform().GetTranslation3D().GetLength();
			Vec3 dispFromParent = globalPose[myIndex].GetTranslation3D() - globalPose[parentIndex].GetTranslation3D();
			Vec3 dirFromParent = dispFromParent.GetNormalized();
			float distToMove = dispFromParent.GetLength() - maxJointDist;
			Vec3 parentPos = globalPose[parentIndex].GetTranslation3D();
			globalPose[parentIndex].SetTranslation3D(parentPos + dirFromParent * distToMove);
		}


		//forward pass
		globalPose[rootIndex].SetTranslation3D(initialRootPos);
		for (int i = (int)chainIndices.size() - 1; i > 0; i--)
		{
			int myIndex = chainIndices[i];
			int childIndex = chainIndices[size_t(i) - 1];
			Vec3 dispToParent = globalPose[myIndex].GetTranslation3D() - globalPose[childIndex].GetTranslation3D();
			Vec3 dirToParent = dispToParent.GetNormalized();
			float maxJointDist = sample.m_skeletonPose[childIndex].GetLocalTransform().GetTranslation3D().GetLength();
			float distToMove = dispToParent.GetLength() - maxJointDist;
			Vec3 childPos = globalPose[childIndex].GetTranslation3D();
			globalPose[childIndex].SetTranslation3D(childPos + dirToParent * distToMove);
		}

		endEffectorDistance = GetDistance3D(targetPosition, globalPose[endEffectorIndex].GetTranslation3D());
		numIter++;
	}

	//recalc local rotations from new global positions
	for (int i = (int)chainIndices.size() - 1; i > 0; i--)
	{
		int myIndex = chainIndices[i];
		int childIndex = chainIndices[size_t(i) - 1];

		Mat44 myGlobalTransform = CalculateModelJointTransform(sample, skeleton, myIndex);
		Mat44 childGlobalTransform = CalculateModelJointTransform(sample, skeleton, childIndex);

		Vec3 origPostion = myGlobalTransform.GetTranslation3D();
		Quaternion origRotation = myGlobalTransform.GetRotation();

		Vec3 origDir = (childGlobalTransform.GetTranslation3D() - origPostion).GetNormalized();
		Vec3 targetDir = (globalPose[childIndex].GetTranslation3D() - globalPose[myIndex].GetTranslation3D()).GetNormalized();

		Quaternion inverseGlobalRot = origRotation.GetInverse();

		origDir = inverseGlobalRot.GetRotatedVector(origDir);
		targetDir = inverseGlobalRot.GetRotatedVector(targetDir);

		Vec3 axis = CrossProduct3D(origDir, targetDir);
		axis.Normalize();
		float angle = GetAngleDegreesBetweenVectors3D(origDir, targetDir);

		Quaternion rotation(axis, angle);

		Quaternion desiredRotation = sample.m_skeletonPose[myIndex].m_rotation * rotation;
		sample.m_skeletonPose[myIndex].m_rotation = Interpolate(sample.m_skeletonPose[myIndex].m_rotation, desiredRotation, alpha);
	}
}

//--------------------------------------------------------------------------------------------
AnimationSample BlendPoses(AnimationSample const& sample1, AnimationSample const& sample2, float fraction)
{
	int numJoints = sample1.GetNumJointPoses();

	AnimationSample blendedPose(numJoints);

	for (int i = 0; i < numJoints; i++)
	{
		JointPose const& pose1 = sample1.m_skeletonPose[i];
		JointPose const& pose2 = sample2.m_skeletonPose[i];

		blendedPose.m_skeletonPose[i] = JointPose::InterpolatePose(pose1, pose2, fraction);	
	}

	return blendedPose;
}
