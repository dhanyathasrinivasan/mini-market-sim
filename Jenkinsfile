pipeline {
    agent {
        label 'windows'
    }

    options {
        timestamps()
        disableConcurrentBuilds()
        buildDiscarder(logRotator(numToKeepStr: '20'))
    }
   
   // THIS TRIGGERS THE AUTO-BUILD ON EVERY GIT COMMIT!
    triggers {
        pollSCM('* * * * *')
    }

    environment {
        BUILD_DIR  = 'build'
        BUILD_TYPE = 'Release'
    }

    stages {
        stage('Checkout') {
            steps {
                echo '=== STEP 1: Pulling Code ==='
                checkout scm
            }
        }

        stage('Configure (CMake)') {
            steps {
                echo '=== STEP 2: Configuring Project with CMake & Ninja ==='
                sh 'cmake -S . -B ${BUILD_DIR} -G Ninja -DCMAKE_BUILD_TYPE=${BUILD_TYPE}'
            }
        }

        stage('Build & Compile') {
            steps {
                echo '=== STEP 3: Compiling C++ Simulator & Tests ==='
                sh 'cmake --build ${BUILD_DIR} --parallel'
            }
        }

        stage('Run Unit Tests') {
            steps {
                echo '=== STEP 4: Executing Automated Tests ==='
                sh 'ctest --test-dir ${BUILD_DIR} --output-on-failure'
            }
        }

        stage('Run Simulator') {
            steps {
                echo '=== STEP 5: Running Market Simulator Output ==='
                sh './${BUILD_DIR}/simulator 15 | tee simulator_output.txt'
            }
        }

        stage('Archive Artifacts') {
            steps {
                echo '=== STEP 6: Archiving Executables & Outputs ==='
                archiveArtifacts artifacts: 'build/simulator, simulator_output.txt', fingerprint: true
            }
        }
    }

    post {
        success {
            echo 'SUCCESS: CI/CD Pipeline succeeded! All tests passed and simulator executed.'
        }
        failure {
            echo 'FAILURE: Pipeline failed! Check the stage logs above.'
        }
        cleanup {
            cleanWs()
        }
    }
}
