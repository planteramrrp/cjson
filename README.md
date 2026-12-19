# cjson
## Usage
`json_field(text, &key, &value, 1)`<br>
`text` is pointer to beginning of first key<br>
returns pointer to beginning of next key
## Example
```
char* key; char* val;

char* ptr = text;
ptr++;
while((ptr = json_field(ptr, &key, &val, 1)) != NULL){
    printf("%s -> %s\n", key, val);
}
```
