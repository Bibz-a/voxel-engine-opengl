#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>


#define ASSERT(x) if (!(x)) __debugbreak();
#define GLCall(x) GLClearError();\
    x;\
    ASSERT(GLLogCall(#x, __FILE__, __LINE__))


static void GLClearError() {
    while (glGetError() != GL_NO_ERROR); //get rid of stored errors
}

static bool GLLogCall(const char* function, const char* file, int line) {
    while (GLenum error = glGetError()) {
        std::cout << "[OpenGL Error] " << error << function <<
        " "<< file <<" : "<< line << std::endl;
        return false;
    }

    return true;
}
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

    
    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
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

    unsigned int buffer;
    GLCall(glGenBuffers(1, &buffer)); //takes a pointer to an unsigned int and the number of buffers to generate
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, buffer)); //binds the buffer to a target (in this case GL_ARRAY_BUFFER)); //
    GLCall(glBufferData(GL_ARRAY_BUFFER,sizeof(positions), positions, GL_STATIC_DRAW));

    unsigned int vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    GLCall(glEnableVertexAttribArray(0));
    GLCall(glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(float)*2, 0));
	

    unsigned int ibo;
    GLCall(glGenBuffers(1, &ibo)); //takes a pointer to an unsigned int and the number of buffers to generate
    GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo)); //binds the buffer to a target (in this case GL_ARRAY_BUFFER)); //
    GLCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW));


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

	std::cout << "VERTEX" << std::endl;
	std::cout << source.VertexSource << std::endl;
	//std::cout << "FRAGMENT" << std::endl;
	//std::cout << source.FragmentSource << std::endl;
    float r = 0.0f;
	float increment = 0.05f;
    float i = 0.05f;
    float t = 0.0f;
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        GLCall(glClear(GL_COLOR_BUFFER_BIT));
        GLCall(glUniform4f(location, r, 0.3f, 0.8f, 1.0f));
        glUniform1f(location1, t); //for each frame u send info from cpu to gpu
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

    glfwTerminate();
    return 0;
}