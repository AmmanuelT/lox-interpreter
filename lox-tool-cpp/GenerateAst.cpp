#include<iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <vector>
#include <map>

std::map<std::string, std::vector<std::string>> classes {
{"Expr",{
            "Binary   : std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right",
            "Grouping : std::shared_ptr<Expr> expression",
            "Literal  : Token value",
            "Unary    : Token op, std::shared_ptr<Expr> right"
            }
    }, 
{"Stmt",{
            "Expression : std::shared_ptr<Expr> expression",
            "Print      : std::shared_ptr<Expr> expression"
            }
    }
};

std::vector<std::string> Stmt = {
      "Expression : std::shared_ptr<Expr> expression",
      "Print      : std::shared_ptr<Expr> expression"
};

std::string to_upper(std::string str){
    std::string upper = "";
    for (char c : str){
        upper += std::toupper(c);
    }
    return upper;
}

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

void generateDerived(std::ostream& output, std::string& baseName, std::string& derivedName, std::vector<std::vector<std::string>>& attributes){
    
    output << "class " + derivedName + baseName + " : public " + baseName + "{\n";
    output << "    public:\n";
    // Attributes
    for (std::vector<std::string> attribute: attributes){
        output << "    const " + attribute[0] + " " + attribute[1] +";\n";
    }

    //Constructor
    output << "    " + derivedName + baseName;
    if (attributes.size() > 0){
        std::string memberInitialization = "";
        std::string classConstructorParameters = "";
        for (std::vector<std::string> attribute: attributes){
            if (memberInitialization.size() > 0) memberInitialization += ", ";
            if (classConstructorParameters.size() > 0) classConstructorParameters += ", ";
            classConstructorParameters += attribute[0] + " " + attribute[1];
            memberInitialization += attribute[1] + "(" + attribute[1] + ")";
        }
        output << "(" + classConstructorParameters + "):\n";
        output << "    " + memberInitialization + "\n";
    } else {
        output << "()";
    }
    output << "    {}\n";

    // Methods
    output << "    std::any accept(std::shared_ptr<Visitor> visitor) const  override;\n";
    output << "};\n\n";

}

void defineVisitor(std::ostream& output, std::string& baseName, std::unordered_map<std::string, std::vector<std::vector<std::string>>>& types){
    output << "class Visitor{\n";
    output << "   public:\n";

    std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator it = types.begin();
    while (it != types.end()){
        std::string typeName = it->first;
        output << "    virtual std::any visit" + typeName + baseName + "(const " + typeName  + baseName + "* expr) const = 0;\n";
        it++;
    }

    output << "};\n\n";

};

void defineAstCpp(std::ostream& output, std::string baseName, std::unordered_map<std::string, std::vector<std::vector<std::string>>>& types){
    output << "#include \""+ baseName + ".h" + "\"\n\n";

    std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator it = types.begin();
    while (it != types.end()){
        std::string typeName = it->first;
        output << "std::any " + typeName + baseName + "::accept(std::shared_ptr<Visitor> visitor) const{\n";
        output<< "     return visitor->visit"+ typeName + baseName + "(this);\n};\n";
        it++;
    }

}

void defineAstHeader(std::ostream& output, std::string baseName, std::unordered_map<std::string, std::vector<std::vector<std::string>>>& types){

    std::string upperBaseName = to_upper(baseName);
    output << "#ifndef " + upperBaseName +"_H\n";
    output << "#define " + upperBaseName +"_H\n";
    output << "#include \"Token.h\"\n";
    output << "#include <any>\n";
    output << "class Visitor; \n\n";
    output << "class " + baseName + " {\n";
    output << "    public:\n";
    output << "    virtual std::any accept(std::shared_ptr<Visitor> visitor) const = 0;\n";
    output << "};\n\n";
    
    
    std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator it = types.begin();
    while (it != types.end()){
        std::string typeName = it->first;
        std::vector<std::vector<std::string>> typeAttributes = it->second;
        generateDerived(output,baseName, typeName, typeAttributes);
        it++;
    }
    output << "\n\n";

    defineVisitor(output, baseName, types);
    
    output << "\n\n";
    output << "#endif";
}

std::unordered_map<std::string, std::vector<std::vector<std::string>>> getDerivedClasses(std::vector<std::string> classConfigs){

    std::unordered_map<std::string, std::vector<std::vector<std::string>>> typeInfo;
    for (std::string str: classConfigs){
        std::string type = strip(str.substr(0,str.find(':')));
        std::vector<std::vector<std::string>> attributes = splitAttributes(str.substr(str.find(':') + 1, str.size()));
        typeInfo[type] = attributes;
    }

    return typeInfo;
    
}

void defineAst(std::string baseName, std::string outputDir){

        std::unordered_map<std::string, std::vector<std::vector<std::string>>> typeInfo = getDerivedClasses(classes[baseName]);

        std::string headerPath = outputDir + baseName + ".h";
        std::ofstream headerFile(headerPath, std::ios::out);
        defineAstHeader(headerFile, baseName, typeInfo);
        headerFile.close();


        std::string headerFileName = baseName + ".h";
        std::string cppPath = outputDir + baseName + ".cpp";
        std::ofstream cppFile(cppPath, std::ios::out);
        defineAstCpp(cppFile, baseName, typeInfo);
        cppFile.close();
};

int main(int argc, char* argv[]){
    
    
    if (argc == 3 ){
        std::string baseName = argv[2];
        std::unordered_map<std::string, std::vector<std::vector<std::string>>> typeInfo = getDerivedClasses(classes[baseName]);
        defineAstHeader(std::cout, baseName, typeInfo);
        defineAstCpp(std::cout, baseName, typeInfo);
    } else {
        defineAst("Expr", "lox-cpp/");
        defineAst("Stmt", "lox-cpp/");
    }

}

