#include<iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <algorithm>

std::vector<std::string> classes = {
"Binary   : std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right",
"Grouping : std::shared_ptr<Expr> expression",
"Literal  : std::string value",
"Unary    : Token op, std::shared_ptr<Expr> right"
};

std::vector<std::string> split(std::string str, std::string token){
    std::vector<std::string>result;
    while(str.size()){
        int index = str.find(token);
        if(index!=std::string::npos){
            if(index > token.size()){
                result.push_back(str.substr(0,index));
            }
            str = str.substr(index+token.size());
        }else{
            result.push_back(str);
            str = "";
        }
    }
    return result;
}

std::string strip(std::string str){
    str.erase(std::remove(str.begin(), str.end(), ' '), str.end());
    return str;

}

std::vector<std::vector<std::string>> splitAttributes(std::string str){
    std::vector<std::vector<std::string>> attributes;

    for (std::string typeAttribute : split(str, ",")){
        std::vector<std::string> sep = split(typeAttribute, " ");
        attributes.push_back({strip(sep[0]), strip(sep[1])});
    }

    return attributes;
}

std::string generateDerived(std::string baseName, std::string className, std::vector<std::vector<std::string>> attributes){
    std::string classDeclaration = "class " + className + baseName + " : public " + baseName + "{\n";
    std::string classAttributes = "    public:\n";
    for (std::vector<std::string> attribute: attributes){
        classAttributes += "    const " + attribute[0] + " " + attribute[1] +";\n";
    }

    std::string classConstructor = "    " + className + baseName + "(";

    if (attributes.size() > 0){
        std::string memberInitialization = "";
        std::string classConstructorParameters = "";
        for (std::vector<std::string> attribute: attributes){
            if (memberInitialization.size() > 0) memberInitialization += ", ";
            if (classConstructorParameters.size() > 0) classConstructorParameters += ", ";
            classConstructorParameters += attribute[0] + " " + attribute[1];
            memberInitialization += attribute[1] + "(" + attribute[1] + ")";
        }
        classConstructor += classConstructorParameters + "):\n";
        classConstructor += "    " + memberInitialization + "\n";
    }
    classConstructor += "    {}\n";
    std::string acceptMethod = "    std::any accept(std::shared_ptr<Visitor> visitor) const  override;\n";

    return classDeclaration + classAttributes + classConstructor + acceptMethod+"};\n\n";

}

std::string defineVisitor( std::string baseName, std::vector<std::string> types){
    std::string classDeclaration = "class Visitor{\n";
    classDeclaration += "   public:\n";
    std::string typeMethods = "";
    for (std::string str: types){
        std::string type = strip(str.substr(0,str.find(':')));
        typeMethods += "    virtual std::any visit" + type + baseName + "(const " + type + baseName + "* expr) const = 0;\n";
    }
    
    return classDeclaration + typeMethods + "};\n\n";
};

void defineAst(std::string outputDir, std::string baseName, std::vector<std::string> types){
    std::string path = "../" + outputDir + ".h";
    std::ofstream file(path, std::ios::out);
    file << "#ifndef EXPR_H\n";
    file << "#define EXPR_H\n";
    file << "#include \"Token.h\"\n";
    file << "#include <any>\n";
    file << "#include <iostream>\n\n";
    file << "class Visitor; \n\n";
    file << "class " + baseName + " {\n";
    file << "    public:\n";
    file << "    virtual std::any accept(std::shared_ptr<Visitor> visitor) const = 0;\n";
    file << "};\n\n";
    

    for (std::string str: types){
        std::string type = strip(str.substr(0,str.find(':')));
        std::vector<std::vector<std::string>> attributes = splitAttributes(str.substr(str.find(':') + 1, str.size()));
        file << generateDerived(baseName, type, attributes);
    }
    
    file << defineVisitor(baseName, types);
    file << "#endif";
    file.close();


    path = "../" + outputDir +".cpp";
    std::ofstream cppFile(path, std::ios::out);
    cppFile << "#include \""+ outputDir + ".h\"\n\n";
    for (std::string str: types){
        std::string type = strip(str.substr(0,str.find(':')));
        cppFile << "std::any " + type + baseName + "::accept(std::shared_ptr<Visitor> visitor) const{\n";
        cppFile << "     return visitor->visit"+ type + baseName + "(this);\n};\n";
    }
}



int main(int argc, char* argv[]){
    if (argc == 1 ){
        std::cerr << "Usage: generate_ast <output directory>" << std::endl;
        return 1;
    }
    std::string outputDir = argv[1];
    defineAst(outputDir, "Expr", classes);

}

