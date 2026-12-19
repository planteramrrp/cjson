# cjson
## Usage
`json_field(text, &key, &value, 1)`
returns pointer to beginning of next key
## Example
```
char* key; char* val;

char* ptr = text;
while((ptr = json_field(ptr, &key, &val, 1)) != NULL){
    printf("%s -> %s\n", key, val);
}
```
