#pragma once
#include "Mesh.h"
#include "Camera.h"
class CShader;
class CGameObject
{
public:
	CGameObject(int nMeshes = 1);
	virtual ~CGameObject();
private:
	int m_nReferences = 0;
public:
	void AddRef() { m_nReferences++; }
	void Release() { if (--m_nReferences <= 0) delete this; }
protected:
	XMFLOAT4 m_xmcColor;		//버텍스 쉐이더에 단계에 연결되어있는 색상 값. COLOR 시멘틴 값을 갖은 정점에 정보에 더해진다.
	//게임 객체는 여러 개의 메쉬를 포함하는 경우 게임 객체가 가지는 메쉬들에 대한 포인터와 그 개수이다. 
	CMesh **m_ppMeshes = NULL;
	int m_nMeshes = 0;
	CShader* m_pShader = NULL;
public: 
	bool m_bActive = true;
	bool m_bCollisionTriger = false;
	bool						m_bBlowingUp = false;
	XMFLOAT4X4 m_xmf4x4World;
	XMFLOAT3					m_xmf3MovingDirection = XMFLOAT3(0.0f, 0.0f, 1.0f);	//움직이는 평행이동 방향을 지정
	float							m_fMovingSpeed = 0.0f;
	float							m_fMovingRange = 0.0f;
	BoundingOrientedBox m_xmBoundingBox;	//
	
	XMFLOAT4 m_xmf4DefaultColor = RANDOM_COLOR;
public:
	void ReleaseUploadBuffers();
	virtual void SetMesh(int nIndex, CMesh* pMesh);
	virtual void SetShader(CShader* pShader);
	virtual void SetColor(XMFLOAT4 xmf4Color);
	virtual void SetActive(bool active) { m_bActive = active; }
	virtual void SetDefaultColor(XMFLOAT4 xmf4Color);
	XMFLOAT4	GetColor();
	void UpdateBoundingBox();
	virtual void Animate(float fTimeElapsed);
	virtual void OnPrepareRender();
	virtual void Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera);
	virtual void CreateShaderVariables(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
		* pd3dCommandList);
	//상수 버퍼의 내용을 갱신한다. 
	virtual void UpdateShaderVariables(ID3D12GraphicsCommandList *pd3dCommandList);
	virtual void ReleaseShaderVariables();

public:
	
	void Rotate(XMFLOAT3* pxmf3Axis, float fAngle);	 //축을 주고 일정 각도로 회전
	//게임 객체의 월드 변환 행렬에서 위치 벡터와 방향(x-축, y-축, z-축) 벡터를 반환한다. 
	XMFLOAT3 GetPosition();	
	XMFLOAT3 GetLook();
	XMFLOAT3 GetUp();
	XMFLOAT3 GetRight();
	//게임 객체의 위치를 설정한다. 
	void SetPosition(float x, float y, float z);
	void SetPosition(XMFLOAT3 xmf3Position);
	//게임 객체를 로컬 x-축, y-축, z-축 방향으로 이동한다.
	void MoveStrafe(float fDistance = 1.0f);
	void MoveUp(float fDistance = 1.0f);
	void MoveForward(float fDistance = 1.0f);
	//게임 객체를 회전(x-축, y-축, z-축)한다. 
	void Rotate(float fPitch = 10.0f, float fYaw = 10.0f, float fRoll = 10.0f);	//특정 각도 축
	//오일러 각으로 회전하는 건데 우린 회전 함수인 쿼터니언 사용해서 해결.
};

class CRotatingObject : public CGameObject
{
public:
	CRotatingObject(int nMeshes = 1);
	virtual ~CRotatingObject();
private:
	XMFLOAT3 m_xmf3RotationAxis;
	float m_fRotationSpeed;
public:
	void SetRotationSpeed(float fRotationSpeed) { m_fRotationSpeed = fRotationSpeed; }
	void SetRotationAxis(XMFLOAT3 xmf3RotationAxis) {
		m_xmf3RotationAxis =
			xmf3RotationAxis;
	}
	virtual void Animate(float fTimeElapsed);
};

class CHeightMapTerrain : public CGameObject
{
public:
	CHeightMapTerrain(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
		* pd3dCommandList, ID3D12RootSignature* pd3dGraphicsRootSignature, LPCTSTR pFileName, int
		nWidth, int nLength, int nBlockWidth, int nBlockLength, XMFLOAT3 xmf3Scale, XMFLOAT4
		xmf4Color);
	virtual ~CHeightMapTerrain();
private:
	//지형의 높이 맵으로 사용할 이미지이다. 
	CHeightMapImage *m_pHeightMapImage;
	//높이 맵의 가로와 세로 크기이다. 
	int m_nWidth;
	int m_nLength;
	//지형을 실제로 몇 배 확대할 것인가를 나타내는 스케일 벡터이다. 
	XMFLOAT3 m_xmf3Scale;
public:
	//지형의 높이를 계산하는 함수이다(월드 좌표계). 높이 맵의 높이에 스케일의 y를 곱한 값이다. 
	float GetHeight(float x, float z) { return(m_pHeightMapImage->GetHeight(x / 
	m_xmf3Scale.x, z / m_xmf3Scale.z)* m_xmf3Scale.y);
}
//지형의 법선 벡터를 계산하는 함수이다(월드 좌표계). 높이 맵의 법선 벡터를 사용한다. 
XMFLOAT3 GetNormal(float x, float z) { 
return(m_pHeightMapImage->GetHeightMapNormal(int(x / m_xmf3Scale.x), int(z /
	m_xmf3Scale.z))); }
	int GetHeightMapWidth() { return(m_pHeightMapImage->GetHeightMapWidth()); }
	int GetHeightMapLength() { return(m_pHeightMapImage->GetHeightMapLength()); }
	XMFLOAT3 GetScale() { return(m_xmf3Scale); }
	//지형의 크기(가로/세로)를 반환한다. 높이 맵의 크기에 스케일을 곱한 값이다. 
	float GetWidth() { return(m_nWidth * m_xmf3Scale.x); }
	float GetLength() { return(m_nLength * m_xmf3Scale.z); }
};

class CExplosiveObject : public CRotatingObject
{
public:
	CExplosiveObject(int nMeshes,ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
		* pd3dCommandList);
	virtual ~CExplosiveObject();



	XMFLOAT3					m_pxmf3Transforms[240];		//폭발을 구현할 친구들을 갖고있어.
	static XMFLOAT3			m_pxmf3SphereVectors[240];
	CRotatingObject*			m_pExplosiveParticle[240];


	float						m_fElapsedTimes = 0.0f;					//시작 시간을 만들어서 비교해서
	float						m_fDuration = 2.0f;						//2 초동안 효과가 나오겠금.
	float						m_fExplosionSpeed = 10.0f;
	float						m_fExplosionRotation = 720.0f;



	virtual void Animate(float fElapsedTime);
	virtual void Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera);

public:

	static void PrepareExplosion();
};