#include "Texture.h"

#include "stb_image/stb_image.h"
#include <iostream>

Texture::Texture(const std::string& path)
	: m_RendererID(0), m_FilePath(path), m_LocalBuffer(nullptr), m_Width(0), m_Height(0), m_BPP(0)
{

	stbi_set_flip_vertically_on_load(1);//if we dont do this, image is flipped
	//flip the image because opengl has 0,0 at the bottom left corner and images have it at the top left corner
	m_LocalBuffer = stbi_load(path.c_str(), &m_Width, &m_Height, &m_BPP, 4); //4 is num of channels: Rgba

	if (!m_LocalBuffer)
		std::cout << "Failed to load: " << stbi_failure_reason() << std::endl;

	GLCall(glGenTextures(1, &m_RendererID)); //create texture obj
	GLCall(glBindTexture(GL_TEXTURE_2D, m_RendererID));//bind and make it the active texture


	//diff types of fitlers

	GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR ));//used when texture is smaller than its actual size
	//gllinear vs glnearest //gllinear picks avg of closer pixels, glnearest picks the closest pixel

	GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));//used when texture is bigger than its actual size
	GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE)); //x direction
	//
	GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
	//glClamptoedge vs glrepeat //clamp to edge will stretch the edge pixels, glrepeat will repeat the texture

	GLCall(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_LocalBuffer));
	//upload image to GPU
	GLCall(glBindTexture(GL_TEXTURE_2D, 0)); //unbind the texture 

	if(m_LocalBuffer)
		stbi_image_free(m_LocalBuffer); //free the CPU from image

}

Texture::~Texture()
{
	GLCall(glDeleteTextures(1, &m_RendererID));
}

void Texture::Bind(unsigned int slot) const
{
	GLCall(glActiveTexture(GL_TEXTURE0 + slot)); //activate the texture slot
	GLCall(glBindTexture(GL_TEXTURE_2D, m_RendererID));

}

void Texture::Unbind() const
{
	GLCall(glBindTexture(GL_TEXTURE_2D, 0));

}
