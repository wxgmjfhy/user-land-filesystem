#ifndef _TYPES_H_
#define _TYPES_H_

// 索引节点占 32 个逻辑块, 每个逻辑块存储 21 个 struct inode_d; 每个文件最多直接索引 6 个逻辑块
// 32 * 21 * 6 = 4032 < 4061
#define NEWFS_SUPER_BLOCK_NUM     1
#define NEWFS_INODE_MAP_BLOCK_NUM 1
#define NEWFS_DATA_MAP_BLOCK_NUM  1
#define NEWFS_INODE_BLOCK_NUM     32
#define NEWFS_DATA_BLOCK_NUM      4061

/******************************************************************************
* SECTION: Type def
*******************************************************************************/
typedef int          boolean;
typedef uint16_t     flag16;

typedef enum newfs_file_type {
    NEWFS_REG_FILE,
    NEWFS_DIR
} NEWFS_FILE_TYPE;

/******************************************************************************
* SECTION: Macro
*******************************************************************************/
#define TRUE                    1
#define FALSE                   0
#define UINT32_BITS             32
#define UINT8_BITS              8

#define NEWFS_MAGIC_NUM           0x2023311703  
#define NEWFS_SUPER_OFS           0
#define NEWFS_ROOT_INO            0

#define NEWFS_ERROR_NONE          0
#define NEWFS_ERROR_ACCESS        EACCES
#define NEWFS_ERROR_SEEK          ESPIPE     
#define NEWFS_ERROR_ISDIR         EISDIR
#define NEWFS_ERROR_NOSPACE       ENOSPC
#define NEWFS_ERROR_EXISTS        EEXIST
#define NEWFS_ERROR_NOTFOUND      ENOENT
#define NEWFS_ERROR_UNSUPPORTED   ENXIO
#define NEWFS_ERROR_IO            EIO     /* Error Input/Output */
#define NEWFS_ERROR_INVAL         EINVAL  /* Invalid Args */

#define NEWFS_MAX_FILE_NAME       128
#define NEWFS_INODE_PER_FILE      1
#define NEWFS_DATA_PER_FILE       6
#define NEWFS_DEFAULT_PERM        0777

#define NEWFS_IOC_MAGIC           'S'
#define NEWFS_IOC_SEEK            _IO(NEWFS_IOC_MAGIC, 0)

#define NEWFS_FLAG_BUF_DIRTY      0x1
#define NEWFS_FLAG_BUF_OCCUPY     0x2

/******************************************************************************
* SECTION: Macro Function
*******************************************************************************/
#define NEWFS_IO_SZ()                     (newfs_super.sz_io)
#define NEWFS_DISK_SZ()                   (newfs_super.sz_disk)
#define NEWFS_DRIVER()                    (newfs_super.fd)

#define NEWFS_ROUND_DOWN(value, round)    ((value) % (round) == 0 ? (value) : ((value) / (round)) * (round))
#define NEWFS_ROUND_UP(value, round)      ((value) % (round) == 0 ? (value) : ((value) / (round) + 1) * (round))

#define NEWFS_BLKS_SZ(blks)               ((blks) * NEWFS_IO_SZ() * 2)
#define NEWFS_ASSIGN_FNAME(pnewfs_dentry, _fname)\ 
                                        memcpy(pnewfs_dentry->name, _fname, strlen(_fname))

#define NEWFS_INO_OFS(ino)                (newfs_super.inode_offset + NEWFS_BLKS_SZ(ino / 8) + (ino % 8) * sizeof(struct newfs_inode_d))
#define NEWFS_DATA_OFS(ino)               (newfs_super.data_offset + NEWFS_BLKS_SZ(ino))

#define NEWFS_IS_DIR(pinode)              (pinode->dentry->ftype == NEWFS_DIR)
#define NEWFS_IS_REG(pinode)              (pinode->dentry->ftype == NEWFS_REG_FILE)

#define NEWFS_DENTRY_PER_BLK              (NEWFS_BLKS_SZ(1) / sizeof(struct newfs_dentry))

/******************************************************************************
* SECTION: FS Specific Structure - In memory structure
*******************************************************************************/
struct newfs_dentry;
struct newfs_inode;
struct newfs_super;

struct custom_options {
	const char*        device;
};

struct newfs_super {
    uint32_t magic;
    int      fd;
    /* TODO: Define yourself */

    int      sz_io;
    int      sz_disk;
    int      sz_blks;
    int      sz_usage;
    
    uint8_t* map_inode;
    int      map_inode_blks;
    int      map_inode_offset;
    int      max_ino;

    uint8_t* map_data;
    int      map_data_blks;
    int      map_data_offset;
    int      max_data;

    int      inode_offset;
    int      data_offset;

    boolean  is_mounted;

    struct newfs_dentry* root_dentry;
};

struct newfs_inode {
    uint32_t ino;
    /* TODO: Define yourself */

    int      size;
    int      dir_cnt;
    
    int      block_num;
    int      block_index[6];
    uint8_t* block_pointer[6];

    struct newfs_dentry* dentry;
    struct newfs_dentry* dentrys;
};

struct newfs_dentry {
    char     name[NEWFS_MAX_FILE_NAME];
    uint32_t ino;
    /* TODO: Define yourself */

    struct newfs_dentry* parent;
    struct newfs_dentry* brother;
    struct newfs_inode*  inode;
    NEWFS_FILE_TYPE      ftype;
};

static inline struct newfs_dentry* new_dentry(char * fname, NEWFS_FILE_TYPE ftype) {
    struct newfs_dentry * dentry = (struct newfs_dentry *)malloc(sizeof(struct newfs_dentry));
    memset(dentry, 0, sizeof(struct newfs_dentry));
    NEWFS_ASSIGN_FNAME(dentry, fname);
    dentry->ftype   = ftype;
    dentry->ino     = -1;
    dentry->inode   = NULL;
    dentry->parent  = NULL;
    dentry->brother = NULL;       
    return dentry;
}

/******************************************************************************
* SECTION: FS Specific Structure - Disk structure
*******************************************************************************/
struct newfs_super_d
{
    uint32_t           magic_num;
    uint32_t           sz_usage;
    
    uint32_t           map_inode_blks;
    uint32_t           map_inode_offset;
    uint32_t           max_ino;

    uint32_t           map_data_blks;
    uint32_t           map_data_offset;
    uint32_t           max_data;

    uint32_t           inode_offset;
    uint32_t           data_offset;
};

struct newfs_inode_d
{
    uint32_t           ino;
    uint32_t           size;
    uint32_t           dir_cnt;
    uint32_t           block_num;
    uint32_t           block_index[6];
    NEWFS_FILE_TYPE    ftype;
};  

struct newfs_dentry_d
{
    char               name[NEWFS_MAX_FILE_NAME];
    NEWFS_FILE_TYPE    ftype;
    uint32_t           ino;
};  

#endif /* _TYPES_H_ */