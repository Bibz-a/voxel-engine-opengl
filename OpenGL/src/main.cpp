#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

#include "Renderer.h"

#include "IndexBuffer.h"
#include "VertexBuffer.h"
#include "VertexArray.h"

struct ShaderProgramSource {
	std::string VertexSource;
	std::string FragmentSource;
};

static ShaderProgramSource ParseShader(const std::string& filepath) {

	std::ifstream stream(filepath);

    enum class ShaderType {
        NONE = -1, VERTEX = 0, FRAGMENT = 1
    };


	std::stringstream ss[2];
	ShaderType type = ShaderType::NONE;

    std::string line;

    while(getline(stream, line)){

        if (line.find("#shader") != std::string::npos){ //found shader
            if (line.find("vertex") != std::string::npos){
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

static unsigned int CompileShader(unsigned int type, const std::string& source) {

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
static unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader)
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
int main(void)
{
    GLFWwindow* window;
	
    /* Initialize the library */
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "OpenGL", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); //enable vsync


    if (glewInit() != GLEW_OK) {
        std::cout << "Glew didnt work" << std::endl;
    }
    std::cout << "Glew version: " << glewGetString(GLEW_VERSION) << " GL Version "<<glGetString(GL_VERSION)<<std::endl;
    {
        float positions[8] = {
                -0.5f, -0.5f, //0
                0.5f, -0.5f, //1
                0.5f, 0.5f, //2
                -0.5f,0.5f, //3
        };

        unsigned int indices[6] = {
                0,1,2,
                2,3,0
        };

        VertexArray va;
        VertexBuffer vb(positions, sizeof(positions));

        VertexBufferLayout layout;
		layout.Push<float>(2); //x, y
		va.AddBuffer(vb, layout);

        IndexBuffer ib(indices, 6);


        //index, num of compoenents, type of data, normalized, stride amount of bytes
        //between each vertex, 

        //vertex shader -> fragment shader -> image on screen
        //vertex shader gets called for each vertex, tells gpu where in window is this vertex
        //provides sum kind of transformation to the vertex, and passes data to the fragment shader
        //frag shader or pixel shader gets called for each pixel
        //determines the color of the pixel

        ShaderProgramSource source = ParseShader("res/shaders/Basic.shader");
        unsigned int shader = CreateShader(source.VertexSource, source.FragmentSource);
        GLCall(glUseProgram(shader));

        int location1 = glGetUniformLocation(shader, "u_Offset");
        ASSERT(location1 != -1);

        glUniform1f(location1, 0);
        int location = glGetUniformLocation(shader, "u_Color");
        ASSERT(location != -1);

        GLCall(glUniform4f(location, 1.0f, 0.0f, 0.0f, 1.0f));

        //std::cout << "VERTEX" << std::endl;
        //std::cout << source.VertexSource << std::endl;
        //std::cout << "FRAGMENT" << std::endl;
        //std::cout << source.FragmentSource << std::endl;
        float r = 0.0f;
        float increment = 0.05f;
        float i = 0.05f;
        float t = 0.0f;

        //clear everything
        GLCall(glBindVertexArray(0)); //stop vbo recording
        GLCall(glUseProgram(0));
        vb.Bind();
        ib.Bind();


        /* Loop until the user closes the window */
        while (!glfwWindowShouldClose(window))
        {
            /* Render here */
            GLCall(glClear(GL_COLOR_BUFFER_BIT));

            GLCall(glUseProgram(shader));
            GLCall(glUniform4f(location, r, 0.3f, 0.8f, 1.0f));
            GLCall(glUniform1f(location1, t)); //for each frame u send info from cpu to gpu

            va.Bind(); //now u jst gotta bind this one vao obj instead of binding buffers, vertices, layout n everything
            ib.Bind();
            GLCall(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr));


            if (t > 1.05f) {
                i = -0.05f;
            }
            else if (t < -1.05f) {
                i = 0.05f;
            }

            t += i;
            if (r > 1.0f) {
                increment = -0.05f;
            }
            else if (r < 0.0f) {
                increment = 0.05f;
            }

            r += increment;
            // glDrawArrays(GL_TRIANGLES,0, 6);
            /* Swap front and back buffers */
            glfwSwapBuffers(window);

            /* Poll for and process events */
            glfwPollEvents();
        }

        glDeleteProgram(shader);


    }
    glfwTerminate();
    return 0;
}