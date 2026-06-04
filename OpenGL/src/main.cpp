#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>

static unsigned int CompileShader(unsigned int type, const std::string& source) {

	unsigned int id = glCreateShader(type);
	const char* src = source.c_str(); //gets a pointer to the first character in the string
    glShaderSource(id, 1, &src, nullptr); 
	//takes the shader id, number of strings, pointer to the string, and an optional length parameter (nullptr means the string is null-terminated)
    glCompileShader(id);

	int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
	if (result == GL_FALSE) {
		int length;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
		char* message = (char*)alloca(length * sizeof(char)); //alloca allocates memory on the stack
		glGetShaderInfoLog(id, length, &length, message);
		std::cout << "Failed to compile " << (type == GL_VERTEX_SHADER ? "vertex" : "fragment") << " shader!" << std::endl;
		std::cout << message << std::endl;
		glDeleteShader(id);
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



	glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
	glValidateProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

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

    if (glewInit() != GLEW_OK) {
        std::cout << "Glew didnt work" << std::endl;
    }
    std::cout << "Glew version: " << glewGetString(GLEW_VERSION) << " GL Version "<<glGetString(GL_VERSION)<<std::endl;
    
    float positions[6] = {
            -0.5f, -0.5f,
            0.0f, 0.5f,
            0.5f, -0.5f
    };

    unsigned int buffer;
	glGenBuffers(1, &buffer); //takes a pointer to an unsigned int and the number of buffers to generate
	glBindBuffer(GL_ARRAY_BUFFER, buffer); //binds the buffer to a target (in this case GL_ARRAY_BUFFER)); //
    glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0); 
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(float)*2, 0);
	
    //index, num of compoenents, type of data, normalized, stride amount of bytes
    //between each vertex, 

    //vertex shader -> fragment shader -> image on screen
    //vertex shader gets called for each vertex, tells gpu where in window is this vertex
	//provides sum kind of transformation to the vertex, and passes data to the fragment shader
    //frag shader or pixel shader gets called for each pixel
    //determines the color of the pixel

    std::string vertexShader =
        "#version 330 core\n"
        "\n"
		"layout(location = 0) in vec4 position;\n"
        "void main()\n"
        "{\n"
            "gl_Position = position;\n"
        "}\n";
    std::string fragmentShader =
        "#version 330 core\n"
        "\n"
        "layout(location = 0) out vec4 color;\n"
        "void main()\n"
        "{\n"
            "color = vec4(1.0, 0.0, 0.0, 1.0);\n"
        "}\n";

	unsigned int shader = CreateShader(vertexShader, fragmentShader);
	glUseProgram(shader);
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);


        glDrawArrays(GL_TRIANGLES,0, 3);
        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}