#pragma once

class IndexBuffer {
private:
	unsigned int m_RendererID;
	unsigned int m_Count; //number of indices in the buffer
public:
	IndexBuffer(const void* data, unsigned int m_Count);
	~IndexBuffer();

	void Bind() const;
	void Unbind() const;

	inline unsigned int GetCount() const { return m_Count; }


};