#include<iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <algorithm>
#include <vector>

std::vector<std::string> classes = {
"Binary   : std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right",
"Grouping : std::shared_ptr<Expr> expression",
"Literal  : Token value",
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

void defineAstCpp(std::ostream& output, std::string baseName, std::string& headerFileName, std::unordered_map<std::string, std::vector<std::vector<std::string>>>& types){
    output << "#include \""+ headerFileName + "\"\n\n";

    std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator it = types.begin();
    while (it != types.end()){
        std::string typeName = it->first;
        output << "std::any " + typeName + baseName + "::accept(std::shared_ptr<Visitor> visitor) const{\n";
        output<< "     return visitor->visit"+ typeName + baseName + "(this);\n};\n";
        it++;
    }

}

void defineAstHeader(std::ostream& output, std::string baseName, std::unordered_map<std::string, std::vector<std::vector<std::string>>>& types){


    output << "#ifndef EXPR_H\n";
    output << "#define EXPR_H\n";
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

int main(int argc, char* argv[]){
    std::unordered_map<std::string, std::vector<std::vector<std::string>>> typeInfo = getDerivedClasses(classes);
    
    if (argc == 1 ){
        std::string outputDir = "/this/is/a/test";
        std::string headerFileName = outputDir.substr(outputDir.find_last_of('/') + 1) + ".h";
        defineAstHeader(std::cout, "Expr", typeInfo);
        defineAstCpp(std::cout, "Expr", headerFileName, typeInfo);
    } else {
        std::string outputDir = argv[1];
        std::unordered_map<std::string, std::vector<std::vector<std::string>>> typeInfo = getDerivedClasses(classes);
        
        std::string headerPath = "../" + outputDir + ".h";
        std::ofstream headerFile(headerPath, std::ios::out);
        defineAstHeader(headerFile, "Expr", typeInfo);
        headerFile.close();


        std::string headerFileName = outputDir.substr(outputDir.find_last_of('/') + 1) + ".h";
        std::string cppPath = "../" + outputDir + ".cpp";
        std::ofstream cppFile(cppPath, std::ios::out);
        defineAstCpp(cppFile, "Expr", headerFileName, typeInfo);
        cppFile.close();
    }

}

