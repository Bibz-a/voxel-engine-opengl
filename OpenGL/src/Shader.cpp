#include "shader.h"
#include <GL/glew.h>

#include <iostream>
#include "Renderer.h"

#include <fstream>
#include <sstream>

Shader::Shader(const std::string& filepath)
	: m_FilePath(filepath), m_RendererID(0)
{
	ShaderProgramSource source = ParseShader(filepath);
	m_RendererID = CreateShader(source.VertexSource, source.FragmentSource);
}

Shader::~Shader()
{
	GLCall(glDeleteProgram(m_RendererID));
}

void Shader::Bind() const
{
	GLCall(glUseProgram(m_RendererID));
}

void Shader::unbind() const
{
	GLCall(glUseProgram(0));
}

void Shader::SetUniform4f(const std::string& name, float v0, float v1, float v2, float v3)
{
	int location = GetUniformLocation(name);
	GLCall(glUniform4f(location, v0, v1, v2, v3));
}

void Shader::SetUniform1f(const std::string& name, float value)
{
	int location = GetUniformLocation(name);
	GLCall(glUniform1f(location, value));
}

void Shader::SetUniform1i(const std::string& name, int value)
{
	int location = GetUniformLocation(name);
	GLCall(glUniform1i(location, value));
}

void Shader::SetUniformMat4f(const std::string& name, const glm::mat4 &matrix)
{
	GLCall(glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, &matrix[0][0]));
}

 ShaderProgramSource Shader::ParseShader(const std::string& filepath) {

	std::ifstream stream(filepath);

	enum class ShaderType {
		NONE = -1, VERTEX = 0, FRAGMENT = 1
	};


	std::stringstream ss[2];
	ShaderType type = ShaderType::NONE;

	std::string line;

	while (getline(stream, line)) {

		if (line.find("#shader") != std::string::npos) { //found shader
			if (line.find("vertex") != std::string::npos) {
				type = ShaderType::VERTEX;

			}
			else if (line.find("fragment") != std::string::npos) {
				type = ShaderType::FRAGMENT;

			}
		}
		else {
			ss[(int)type] << line << '\n'; //add the line to the appropriate stringstream
		}
	}

	return { ss[0].str(), ss[1].str() }; //return as the struct
}


unsigned int Shader::CompileShader(unsigned int type, const std::string& source) {

	unsigned int id = glCreateShader(type);
	const char* src = source.c_str(); //gets a pointer to the first character in the string
	GLCall(glShaderSource(id, 1, &src, nullptr));
	//takes the shader id, number of strings, pointer to the string, and an optional length parameter (nullptr means the string is null-terminated)
	GLCall(glCompileShader(id));

	int result;
	GLCall(glGetShaderiv(id, GL_COMPILE_STATUS, &result));
	if (result == GL_FALSE) {
		int length;
		GLCall(glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length));
		char* message = (char*)alloca(length * sizeof(char)); //alloca allocates memory on the stack
		GLCall(glGetShaderInfoLog(id, length, &length, message));
		std::cout << "Failed to compile " << (type == GL_VERTEX_SHADER ? "vertex" : "fragment") << " shader!" << std::endl;
		std::cout << message << std::endl;
		GLCall(glDeleteShader(id));
		return 0;
	}
	return id;

}
unsigned int Shader::CreateShader(const std::string& vertexShader, const std::string& fragmentShader)
{
	//the strings are the source code for the shaders
	//we compile them and link them together to create a shader program
	//gives us a id for the shader and we can bind it later

	unsigned int program = glCreateProgram();
	unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
	unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);

	GLCall(glAttachShader(program, vs));
	GLCall(glAttachShader(program, fs));
	GLCall(glLinkProgram(program));
	GLCall(glValidateProgram(program));

	GLCall(glDeleteShader(vs));
	GLCall(glDeleteShader(fs));

	return program;
}
unsigned int Shader::GetUniformLocation(const std::string& name)
{
	if (m_UniformLocationCache.find(name) != m_UniformLocationCache.end()) //check if the location is already in the cache
		return m_UniformLocationCache[name];
	int location1 = glGetUniformLocation(m_RendererID, name.c_str());
	if (location1 == -1) {
		std::cout << "This uniform "<<name<< " doesnt exist" << std::endl;
	}
	m_UniformLocationCache[name] = location1; //add the location to the cache stops it from calling glGetUniformLocation every time we set a uniform
	return location1;
}

